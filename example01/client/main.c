#include <stdlib.h>
#include <string.h>
#include <systemd/sd-bus.h>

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
	sd_bus_unref(bus);
	printf("Disconnect from D-Bus\n");

	return result < 0 ? EXIT_FAILURE : EXIT_SUCCESS;
}
