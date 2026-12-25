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
	result = sd_bus_get_property(
		bus,
		SERVICE_NAME,
		OBJECT_PATH,
		INTERFACE_NAME,
		"age",
		&error,
		&message,
		"i"
	);

	if (result < 0) {
		printf("Failed to get property: %s\n", error.message);
		sd_bus_error_free(&error);
		sd_bus_message_unref(message);
		sd_bus_unref(bus);

		return EXIT_FAILURE;
	}

	int response;
	result = sd_bus_message_read(message, "i", &response);

	if (result < 0) {
		printf("Failed to read property: %s\n", strerror(-result));
		sd_bus_error_free(&error);
		sd_bus_message_unref(message);
		sd_bus_unref(bus);

		return EXIT_FAILURE;
	}
	
	printf("Age: %d\n", response);
	sd_bus_error_free(&error);
	sd_bus_message_unref(message);
	sd_bus_unref(bus);
	printf("Disconnect from D-Bus\n");

	return result < 0 ? EXIT_FAILURE : EXIT_SUCCESS;
}
