# example 05
Server:  

- modify `sd_bus_add_object_vtable` call

Client:

- Nothing new

## void *userdata
In the previous example we were just passing an integer but normally it's used to pass a structs. Think about it like passing an object, so your methods can work with any data.
