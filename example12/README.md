# example 12
Server:  

- Interface
	- `SD_BUS_METHOD` to return value

Client:

- `sd_bus_call_method` to get returned value

## call method
Quick example showing how to get return value (which is the same as getting returned property value... because under the hood we are just reading message the same way).
