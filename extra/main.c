#include <stdlib.h>
#include <string.h>
#include <systemd/sd-bus-protocol.h>
#include <systemd/sd-bus.h>

const char* SERVICE_NAME = "org.freedesktop.portal.Desktop";
const char* OBJECT_PATH = "/org/freedesktop/portal/desktop";
const char* GI_INTERFACE = "org.freedesktop.portal.GlobalShortcuts";
const char* REG_INTERFACE = "org.freedesktop.host.portal.Registry";

static sd_bus* bus = NULL;
static sd_bus_slot* slot = NULL;
static sd_bus_message* message = NULL;
static sd_bus_error error = SD_BUS_ERROR_NULL;
static int result;

int print_handler(sd_bus_message *message, void *userdata, sd_bus_error *error) {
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

	if (result < 0){
		printf("Failed to register: %s\n", error.message);
		return EXIT_FAILURE;
	}

	result = sd_bus_call_method(bus, SERVICE_NAME, OBJECT_PATH, GI_INTERFACE, "CreateSession", &error, &message, "a{sv}", 0);

	if (result < 0){
		printf("Failed to create session: %s\n", error.message);
		return EXIT_FAILURE;
	}

	printf("Method called\n");

	char* response;
	result = sd_bus_message_read(message, "o", &response);

	if (result < 0){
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
