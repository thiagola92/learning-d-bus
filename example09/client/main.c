#include <stdlib.h>
#include <string.h>
#include <systemd/sd-bus.h>

const char* SERVICE_NAME = "com.thiagola92";
const char* OBJECT_PATH = "/Manager";
const char* INTERFACE_NAME = "Manager.Listener";

int* get_service_age(sd_bus* bus, int* result, sd_bus_error* error) {
	int* age = (int*)malloc(sizeof(int));
	*result = sd_bus_get_property_trivial(
		bus,
		SERVICE_NAME,
		OBJECT_PATH,
		INTERFACE_NAME,
		"age",
		error,
		'i',
		age
	);

	if (*result < 0) {
		printf("Failed to get property: %s\n", error->message);
		return NULL;
	}

	return age;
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
	int *age = get_service_age(bus, &result, &error);

	if (result < 0) {
		free(age);
		sd_bus_error_free(&error);
		sd_bus_unref(bus);

		return EXIT_FAILURE;
	}
	
	printf("Age before: %d\n", *age);
	set_service_age(bus, &result, &error, 7);

	if (result < 0) {
		free(age);
		sd_bus_error_free(&error);
		sd_bus_unref(bus);

		return EXIT_FAILURE;
	}

	printf("Age updated\n");

	free(age);
	age = get_service_age(bus, &result, &error);

	if (result < 0) {
		free(age);
		sd_bus_error_free(&error);
		sd_bus_unref(bus);

		return EXIT_FAILURE;
	}
	
	printf("Age now: %d\n", *age);
	free(age);
	sd_bus_error_free(&error);
	sd_bus_unref(bus);
	printf("Disconnect from D-Bus\n");

	return result < 0 ? EXIT_FAILURE : EXIT_SUCCESS;
}
