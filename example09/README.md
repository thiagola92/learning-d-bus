# example 09
Server:  

- Nothing new

Client:

- `sd_bus_get_property_trivial`

# get property value
Our `get_service_age` was getting a little too long, if you have trust in your service, you can use the `sd_bus_get_property_trivial` to get the value of the property. Notice that it only requires you to tell the type of the value and passing a variable to store the address (it's your job to free later).  

It's funny that we totally removed the necessity of `sd_bus_message* message = NULL;` from our code. Let's remove for now but we will need it back for more complex examples.
