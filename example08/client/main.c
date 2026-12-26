#include <stdlib.h>
#include <string.h>
#include <systemd/sd-bus.h>

const char* SERVICE_NAME = "com.thiagola92";
const char* OBJECT_PATH = "/Manager";
const char* INTERFACE_NAME = "Manager.Listener";

int get_service_age(sd_bus* bus, int* result, sd_bus_error* error, sd_bus_message* message) {
	*result = sd_bus_get_property(
		bus,
		SERVICE_NAME,
		OBJECT_PATH,
		INTERFACE_NAME,
		"age",
		error,
		&message,
		"i"
	);

	if (*result < 0) {
		printf("Failed to get property: %s\n", error->message);
		return -1;
	}

	int response;
	*result = sd_bus_message_read(message, "i", &response);

	if (*result < 0) {
		printf("Failed to read property: %s\n", strerror(-*result));
		return -1;
	}

	return response;
}

void set_service_age(sd_bus* bus, int* result, sd_bus_error* error, int new_age) {
	*result = sd_bus_set_property(
		bus,
		SERVICE_NAME,
		OBJECT_PATH,
		INTERFACE_NAME,
		"age",
		error,
		"i",
		new_age
	);

	if (result < 0) {
		printf("Failed to set property: %s\n", error->message);
	}
}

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
	int age = get_service_age(bus, &result, &error, message);

	if (result < 0) {
		sd_bus_error_free(&error);
		sd_bus_message_unref(message);
		sd_bus_unref(bus);

		return EXIT_FAILURE;
	}
	
	printf("Age before: %d\n", age);
	set_service_age(bus, &result, &error, 7);

	if (result < 0) {
		sd_bus_error_free(&error);
		sd_bus_message_unref(message);
		sd_bus_unref(bus);

		return EXIT_FAILURE;
	}

	printf("Age updated\n");

	age = get_service_age(bus, &result, &error, message);

	if (result < 0) {
		sd_bus_error_free(&error);
		sd_bus_message_unref(message);
		sd_bus_unref(bus);

		return EXIT_FAILURE;
	}
	
	printf("Age now: %d\n", age);
	sd_bus_error_free(&error);
	sd_bus_message_unref(message);
	sd_bus_unref(bus);
	printf("Disconnect from D-Bus\n");

	return result < 0 ? EXIT_FAILURE : EXIT_SUCCESS;
}
