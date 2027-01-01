#include <stdlib.h>
#include <string.h>
#include <systemd/sd-bus-protocol.h>
#include <systemd/sd-bus.h>

// Macro so we can check if the line is ok.
#define IS_OK(fun, ret)                                          \
	result = fun;                                                \
	if (result < 0) {                                            \
		printf("This line is failing: %s\n", strerror(-result)); \
		return ret;                                              \
	}

// Macro so we can check if the line is fine.
#define IS_FINE(fun, ret)                                    \
	result = fun;                                            \
	if (result < 0) {                                        \
		printf("This line is failing: %s\n", error.message); \
		return ret;                                          \
	}

const char* SERVICE_NAME = "org.freedesktop.portal.Desktop";
const char* OBJECT_PATH = "/org/freedesktop/portal/desktop";
const char* GI_INTERFACE = "org.freedesktop.portal.GlobalShortcuts";
const char* REG_INTERFACE = "org.freedesktop.host.portal.Registry";
const char* REQ_INTERFACE = "org.freedesktop.portal.Request";
const char* TOKEN_NAME = "token_name";

static int result = 0;
static int can_ignore = 0;
static sd_bus* bus = NULL;
static sd_bus_error error = SD_BUS_ERROR_NULL;

static int _on_shortcut_activated(sd_bus_message* m, void* userdata, sd_bus_error* ret_error) {
	// Print the whole reply.
	sd_bus_message_dump(m, stdout, 0);

	return 0;
}

static int _on_bind_shortcuts_response(sd_bus_message* m, void* u, sd_bus_error* e) {
	sd_bus_slot* s = NULL;
	uint32_t r = -1;
	char* p = NULL;

	IS_OK(sd_bus_message_read(m, "u", &r), 0);
	printf("Response result: %d\n", r);
	IS_OK(sd_bus_match_signal(bus, &s, SERVICE_NAME, OBJECT_PATH, GI_INTERFACE, "Activated", _on_shortcut_activated, NULL), 0);
	printf("Press the shortcut to be it activated.\n");

	return 0;
}

static int bind_shortcuts(char* p) {
	sd_bus_slot* s = NULL;
	sd_bus_message* m = NULL;
	sd_bus_message* r = NULL;

	IS_OK(sd_bus_message_new_method_call(bus, &m, SERVICE_NAME, OBJECT_PATH, GI_INTERFACE, "BindShortcuts"), 0);

	// session_handle: "o"
	IS_OK(sd_bus_message_append(m, "o", p), 0);

	// shortcuts: "a(sa{sv})"
	IS_OK(sd_bus_message_open_container(m, 'a', "(sa{sv})"), 0); // Open array.
	IS_OK(sd_bus_message_open_container(m, 'r', "sa{sv}"), 0); // Open struct.
	IS_OK(sd_bus_message_append(m, "s", "shortcut-id-example"), 0);
	IS_OK(sd_bus_message_open_container(m, 'a', "{sv}"), 0); // Open dictionary.
	IS_OK(sd_bus_message_append(m, "{sv}", "description", "s", "Description example"), 0);
	IS_OK(sd_bus_message_append(m, "{sv}", "preferred_trigger", "s", "CTRL+ALT+M"), 0);
	IS_OK(sd_bus_message_close_container(m), 0); // Close dictionary.
	IS_OK(sd_bus_message_close_container(m), 0); // Close struct.
	IS_OK(sd_bus_message_close_container(m), 0); // Close array.

	// parent_window: "s"
	IS_OK(sd_bus_message_append(m, "s", ""), 0);

	// options: "a{sv}"
	IS_OK(sd_bus_message_open_container(m, 'a', "{sv}"), 0); // Open dictionary.
	IS_OK(sd_bus_message_append(m, "{sv}", "handle_token", "s", TOKEN_NAME), 0);
	IS_OK(sd_bus_message_close_container(m), 0); // Close dictionary.

	IS_FINE(sd_bus_call(bus, m, 0, &error, &r), 0);
	printf("Shortcuts bind requested\n");

	char* o = NULL;

	IS_OK(sd_bus_message_read(r, "o", &o), EXIT_FAILURE);
	printf("Object path: %s\n", o);
	IS_OK(sd_bus_match_signal(bus, &s, SERVICE_NAME, o, REQ_INTERFACE, "Response", _on_bind_shortcuts_response, NULL), EXIT_FAILURE);
	printf("Subscribed to bind shortcuts responses\n");

	return 0;
}

static int _on_create_session_response(sd_bus_message* m, void* u, sd_bus_error* e) {
	uint32_t r = -1;
	char* p = NULL;

	// This response will be triggered again after calling "BindShortcuts" so let's ignore.
	if (can_ignore == 1) {
		return 0;
	}

	IS_OK(sd_bus_message_read(m, "u", &r), 0);
	printf("Response result: %d\n", r);
	IS_OK(sd_bus_message_enter_container(m, 'a', "{sv}"), 0); // Enter dictionary.

	for (;can_ignore == 0;) {
		char* k = NULL;
		char* v = NULL;

		IS_OK(sd_bus_message_enter_container(m, 'e', "sv"), 0); // Enter dictionary entry.
		IS_OK(sd_bus_message_read(m, "s", &k), 0);
		IS_OK(sd_bus_message_enter_container(m, 'v', "s"), 0); // Enter variant.
		IS_OK(sd_bus_message_read(m, "s", &v), 0);
		IS_OK(sd_bus_message_exit_container(m), 0); // Leave variant.
		IS_OK(sd_bus_message_exit_container(m), 0); // Leave dictionary entry.

		if (strcmp(k, "session_handle") == 0) {
			p = strdup(v);
			printf("Session: %s\n", p);
			break;
		}
	}

	IS_OK(sd_bus_message_exit_container(m), 0); // Leave dictionary.
	
	can_ignore = 1;

	return bind_shortcuts(p);
}

int main(void) {
	sd_bus_slot* slot = NULL;
	sd_bus_message* message = NULL;
	sd_bus_message* reply = NULL;

	IS_OK(sd_bus_open_user(&bus), EXIT_FAILURE);

	printf("Connected to D-Bus\n");

	IS_OK(sd_bus_call_method(bus, SERVICE_NAME, OBJECT_PATH, REG_INTERFACE, "Register", &error, &reply, "sa{sv}", "com.thiagola92", NULL), EXIT_FAILURE);

	printf("Registered to XDG Desktop Portal\n");

	// I already showed you this way of calling methods.
	IS_FINE(
		sd_bus_call_method(
			bus,
			SERVICE_NAME,
			OBJECT_PATH,
			GI_INTERFACE,
			"CreateSession",
			&error,
			&reply,
			"a{sv}",
			2, // How many entries the dictionary has.
			"handle_token", // Key
			"s", // Variant type (required to inform the type before the value)
			TOKEN_NAME, // Value
			"session_handle_token", // Key
			"s", // Variant type
			TOKEN_NAME // Value
		),
		EXIT_FAILURE
	);

	// But you could also construct little by little and call it.
	// IS_OK(sd_bus_message_new_method_call(bus, &message, SERVICE_NAME, OBJECT_PATH, GI_INTERFACE, "CreateSession"), EXIT_FAILURE);
	// IS_OK(sd_bus_message_open_container(message, 'a', "{sv}"), EXIT_FAILURE); // It will count how many entries you inserted.
	// IS_OK(sd_bus_message_append(message, "{sv}", "handle_token", "s", TOKEN_NAME), EXIT_FAILURE);
	// IS_OK(sd_bus_message_append(message, "{sv}", "session_handle_token", "s", TOKEN_NAME), EXIT_FAILURE);
	// IS_OK(sd_bus_message_close_container(message), EXIT_FAILURE);
	// IS_FINE(sd_bus_call(bus, message, 0, &error, &reply), EXIT_FAILURE);

	printf("Session requested\n");

	char* object_path = NULL;

	IS_OK(sd_bus_message_read(reply, "o", &object_path), EXIT_FAILURE);
	printf("Session: %s\n", object_path);
	IS_OK(sd_bus_match_signal(bus, &slot, SERVICE_NAME, object_path, REQ_INTERFACE, "Response", _on_create_session_response, NULL), EXIT_FAILURE);

	printf("Subscribed to responses\n");

	// Infinity loop.
	while (1) {
		result = sd_bus_wait(bus, 1000);
		result = sd_bus_process(bus, NULL);
	}

	printf("Disconnect from D-Bus\n");

	return result < 0 ? EXIT_FAILURE : EXIT_SUCCESS;
}
