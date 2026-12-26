# example 11
Server:  

- Interface
	- `SD_BUS_METHOD` with arguments

Client:

- `sd_bus_call_method` with arguments

## call method
Instead of sending multiple bus messages to set multiple values, we can call one method to set muliple values!  

Note: If you ever used Godot you may remember in that in the past they used to have a RPC to change property and RPC for executing methods... They removed because it didn't make sense making many RPC to change multiple properties when you could make one call for a method.
