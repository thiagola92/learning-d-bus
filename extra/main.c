#include <stdlib.h>
#include <string.h>
#include <systemd/sd-bus-protocol.h>
#include <systemd/sd-bus.h>

// Macro so we can check if the message is being built correctly.
#define MSG_OK(f) result = f;\
if (result < 0) {\
	printf("Failed to build message: %s\n", strerror(-result));\
	return EXIT_FAILURE;\
}

const char* SERVICE_NAME = "org.freedesktop.portal.Desktop";
const char* OBJECT_PATH = "/org/freedesktop/portal/desktop";
const char* GI_INTERFACE = "org.freedesktop.portal.GlobalShortcuts";
const char* REG_INTERFACE = "org.freedesktop.host.portal.Registry";
const char* TOKEN_NAME = "token_name";

static sd_bus* bus = NULL;
static sd_bus_slot* slot = NULL;
static sd_bus_message* message = NULL;
static sd_bus_error error = SD_BUS_ERROR_NULL;
static int result;

int print_handler(sd_bus_message* message, void* userdata, sd_bus_error* error) {
	printf("Signal happened!\n");
	return 0;
}

int main(void) {
	result = sd_bus_open_user(&bus);

	if (result < 0) {
		printf("Failed to connect to D-Bus: %s\n", strerror(-result));
		return EXIT_FAILURE;
	}

	printf("Connected to D-Bus\n");

	result = sd_bus_call_method(bus, SERVICE_NAME, OBJECT_PATH, REG_INTERFACE, "Register", &error, &message, "sa{sv}", "com.thiagola92", NULL);

	if (result < 0) {
		printf("Failed to register: %s\n", error.message);
		return EXIT_FAILURE;
	}

	// This doesn't work, we need to manually create the container.
	// result = sd_bus_call_method(
	// 	bus,
	// 	SERVICE_NAME,
	// 	OBJECT_PATH,
	// 	GI_INTERFACE,
	// 	"CreateSession",
	// 	&error,
	// 	&message,
	// 	"a{sv}",
	// 	"handle_token",			// Key
	// 	"s",					// Variant type requires you to inform the type before the value
	// 	TOKEN_NAME,				// Value
	// 	"session_handle_token",	// Key
	// 	"s",					// Variant
	// 	TOKEN_NAME				// Value
	// );

	MSG_OK(sd_bus_message_new_method_call(bus, &message, SERVICE_NAME, OBJECT_PATH, GI_INTERFACE, "CreateSession"));
	MSG_OK(sd_bus_message_open_container(message, 'a', "{sv}"));
	MSG_OK(sd_bus_message_append(message, "{sv}", "handle_token", "s", TOKEN_NAME));
	MSG_OK(sd_bus_message_append(message, "{sv}", "session_handle_token", "s", TOKEN_NAME));
	MSG_OK(sd_bus_message_close_container(message));

	sd_bus_message* reply = NULL;
	result = sd_bus_call(bus, message, 0, &error, &reply);

	if (result < 0) {
		printf("Failed to create session: %s\n", error.message);
		return EXIT_FAILURE;
	}

	printf("Method called\n");

	char* response;
	result = sd_bus_message_read(message, "o", &response);

	if (result < 0) {
		printf("Failed to read message: %s\n", strerror(-result));
		return EXIT_FAILURE;
	}

	printf("Session: %s\n", response);

	// Infinity loop.
	for (;;) {
		result = sd_bus_wait(bus, 1000);
		result = sd_bus_process(bus, NULL);
	}

	printf("Disconnect from D-Bus\n");

	return result < 0 ? EXIT_FAILURE : EXIT_SUCCESS;
}
