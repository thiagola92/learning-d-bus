#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <systemd/sd-bus-protocol.h>
#include <systemd/sd-bus-vtable.h>
#include <systemd/sd-bus.h>

const char* SERVICE_NAME = "com.thiagola92";
const char* OBJECT_PATH = "/Manager";
const char* INTERFACE_NAME = "Manager.Listener";

int get_age(
	sd_bus* bus,
	const char* path,
	const char* interface,
	const char* property,
	sd_bus_message* reply,
	void* userdata,
	sd_bus_error* ret_error
) {
	int age = 1;
	return sd_bus_message_append(reply, "i", age);
}

const sd_bus_vtable virtual_table[] = {
	SD_BUS_VTABLE_START(0),
	SD_BUS_PROPERTY("age", "i", get_age, 0, SD_BUS_VTABLE_PROPERTY_CONST),
	SD_BUS_VTABLE_END,
};

const sd_bus_vtable virtual_table_2[] = {
	SD_BUS_VTABLE_START(0),
	SD_BUS_PROPERTY("age2", "i", get_age, 0, SD_BUS_VTABLE_PROPERTY_CONST),
	SD_BUS_VTABLE_END,
};

int main(void) {
	sd_bus_slot* slot = NULL;
	sd_bus* bus = NULL;
	int result = 0;

	result = sd_bus_open_user(&bus);

	if (result < 0) {
		printf("Failed to connect to D-Bus: %s\n", strerror(-result));
		sd_bus_unref(bus);

		return EXIT_FAILURE;
	}

	printf("Connected to D-Bus\n");

	result = sd_bus_request_name(bus, SERVICE_NAME, 0);

	if (result < 0) {
		printf("Failed to request name: %s\n", strerror(-result));
		sd_bus_unref(bus);

		return EXIT_FAILURE;
	}

	result = sd_bus_add_object_vtable(bus, &slot, OBJECT_PATH, INTERFACE_NAME, virtual_table, NULL);

	if (result < 0) {
		printf("Failed to add object: %s\n", strerror(-result));
		sd_bus_slot_unref(slot);
		sd_bus_unref(bus);

		return EXIT_FAILURE;
	}

	printf("Setted virtual table\n");

	result = sd_bus_add_object_vtable(bus, &slot, OBJECT_PATH, INTERFACE_NAME, virtual_table_2, NULL);

	if (result < 0) {
		printf("Failed to add object: %s\n", strerror(-result));
		sd_bus_slot_unref(slot);
		sd_bus_unref(bus);

		return EXIT_FAILURE;
	}

	printf("Setted virtual table 2\n");

	if (result < 0) {
		printf("Failed to request name: %s\n", strerror(-result));
		sd_bus_slot_unref(slot);
		sd_bus_unref(bus);

		return EXIT_FAILURE;
	}

	printf("Service name registered\n");

	// Loop forever.
	for (;;) {
		result = sd_bus_process(bus, NULL);

		if (result < 0) {
			printf("Failed to process a request: %s\n", strerror(-result));
			break;
		}

		if (result > 0) {
			continue;
		}

		result = sd_bus_wait(bus, -1);

		if (result < 0) {
			printf("Failed to wait a request: %s\n", strerror(-result));
			break;
		}
	}

	sd_bus_slot_unref(slot);
	sd_bus_unref(bus);
	printf("Disconnect from D-Bus\n");

	return result < 0 ? EXIT_FAILURE : EXIT_SUCCESS;
}
