# example 04
Server:  

- modify `sd_bus_add_object_vtable` call

Client:

- Nothing new

## void *userdata
We were calling `sd_bus_add_object_vtable` with the last param as `NULL`, it just happens that this last param is an extra data that we can pass to the function (in the documentation will be `void *userdata`). This means that we could have passed extra data to the function we had before...
