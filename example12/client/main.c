#include <stdlib.h>
#include <string.h>
#include <systemd/sd-bus.h>

const char* SERVICE_NAME = "com.thiagola92";
const char* OBJECT_PATH = "/Manager";
const char* INTERFACE_NAME = "Manager.Listener";

int main(void) {
	sd_bus* bus = NULL;
	int result = 0;

	result = sd_bus_open_user(&bus);

	if (result < 0) {
		printf("Failed to connect to D-Bus: %s\n", strerror(-result));
		sd_bus_unref(bus);

		return EXIT_FAILURE;
	}

	printf("Connected to D-Bus\n");

	sd_bus_error error = SD_BUS_ERROR_NULL;
	sd_bus_message* message = NULL;
	result = sd_bus_call_method(
		bus,
		SERVICE_NAME,
		OBJECT_PATH,
		INTERFACE_NAME,
		"print",
		&error,
		&message,
		"ii",
		10,
		20
	);

	if (result < 0) {
		printf("Failed to call method: %s\n", error.message);
		sd_bus_error_free(&error);
		sd_bus_message_unref(message);
		sd_bus_unref(bus);
		
		return EXIT_FAILURE;
	}
	
	printf("Method called\n");

	int response;
	result = sd_bus_message_read(message, "i", &response);

	if (result < 0) {
		printf("Failed to read message: %s\n", strerror(-result));
		sd_bus_error_free(&error);
		sd_bus_message_unref(message);
		sd_bus_unref(bus);
		
		return EXIT_FAILURE;
	}

	printf("Return value: %d\n", response);
	sd_bus_error_free(&error);
	sd_bus_message_unref(message);
	sd_bus_unref(bus);
	printf("Disconnect from D-Bus\n");

	return result < 0 ? EXIT_FAILURE : EXIT_SUCCESS;
}
