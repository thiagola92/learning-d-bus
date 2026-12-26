# example 10
Server:  

- Interface
	- `SD_BUS_METHOD`

Client:

- `sd_bus_call_method`

## call method
Much more useful then properties! When you send a bus message to get/set a property, you are nothing more than running a function to get the value and returning. Well, it happens that calling methods is basically the same but with many advantages.

In this example we made the basic "print hello" but you are going o understand why methods are much more useful than properties.
