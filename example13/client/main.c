#include <stdlib.h>
#include <string.h>
#include <systemd/sd-bus-protocol.h>
#include <systemd/sd-bus.h>

const char* SERVICE_NAME = "com.thiagola92";
const char* OBJECT_PATH = "/Manager";
const char* INTERFACE_NAME = "Manager.Listener";

int print_handler(sd_bus_message *message, void *userdata, sd_bus_error *error) {
	printf("Signal happened!\n");
	return 0;
}

int main(void) {
	sd_bus* bus = NULL;
	sd_bus_slot* slot = NULL;
	int result = 0;

	result = sd_bus_open_user(&bus);

	if (result < 0) {
		printf("Failed to connect to D-Bus: %s\n", strerror(-result));
		sd_bus_unref(bus);

		return EXIT_FAILURE;
	}

	printf("Connected to D-Bus\n");

	result = sd_bus_match_signal(
		bus,
		&slot,
		SERVICE_NAME,
		OBJECT_PATH,
		INTERFACE_NAME,
		"printed",
		print_handler,
		NULL
	);

	if (result < 0) {
		printf("Failed to subscribe to signal: %s\n", strerror(-result));
		sd_bus_unref(bus);
		sd_bus_slot_unref(slot);
		
		return EXIT_FAILURE;
	}

	printf("Subscribed to signal\n");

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
		""
	);

	if (result < 0) {
		printf("Failed to call method: %s\n", error.message);
		sd_bus_error_free(&error);
		sd_bus_message_unref(message);
		sd_bus_unref(bus);
		sd_bus_slot_unref(slot);
		
		return EXIT_FAILURE;
	}
	
	printf("Method called\n");

	for (;;) {
        result = sd_bus_wait(bus, 1000);
        result = sd_bus_process(bus, NULL);
    }
	
	sd_bus_error_free(&error);
	sd_bus_message_unref(message);
	sd_bus_unref(bus);
	sd_bus_slot_unref(slot);
	printf("Disconnect from D-Bus\n");

	return result < 0 ? EXIT_FAILURE : EXIT_SUCCESS;
}
