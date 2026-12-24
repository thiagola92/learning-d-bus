# example 01
Server:  

- Setup interface
	- `SD_BUS_PROPERTY`
- `sd_bus_message_append`

Client:

- `sd_bus_get_property`
- `sd_bus_message_read`

## read-only property
To declare that our virtual table has a property, we use the `SD_BUS_PROPERTY`.  

This macro can be used more than one way, but in this example we will use the easiest to understand: Client request property X and we execute a method to give a response.  

```C
int get_X(
	sd_bus* bus,
	const char* path,
	const char* interface,
	const char* property,
	sd_bus_message* reply,
	void* userdata,
	sd_bus_error* ret_error
) {
	// In our case we want to return x to the client.
	int x = 1000;
	
	return sd_bus_message_append(reply, "i", x);
}
```

This method needs to have a bunch of parameters that may or not be useful for your use case. But the most important right now is the `sd_bus_message` which let you modify the reply that the user will receive.  

In our case we are adding an integer (`"i"`) to our message. This field is used to describe the data that will come after it (in our case we only put `x`).  

## type system
D-Bus use a string to inform the fields that the message will have, in our case we informed that we would have one integer so `"i"` was used. But this string can be much more complex:  

```bash
# 32-bit integer
i

# Two 32-bit integers
ii

# 64-bit integer
x

# boolean, 64-bit integer, unsigned 64-bit integer
bxt

# string
s
```

Well, I think you get the point... A letter for a type and you can combine them to tell that will have multiple types. There are more complex types like array, struct and dictonary:   

```bash
# array of 32-bit integers
ai

# array of array of 32-bit integers
aai

# array of strings, 32-bit integers
asi

# struct that has two 32-bit integers
(ii)

# 64-bit integer, struct that has an array of strings and a 32-bit integer
x(asi)

# array of structs that have a string and 32-bit integer
a(si)

# dictionary with 32-bit integer as key and 32-bit integer as value
a{ii}

# dictionary with string as key and 32-bit integer as value
a{si}
```

Dictionary being a little more complex because it needs the "a" before the "{" and "}". It needs two have exactly two fields inside and the first one needs to be basic. And probably others details...  

There is two basic types that relative to strings that you will see a lot:  

```bash
# object pah (e.g. "/com/thiagola92/Manager")
o

# signature (e.g. "a(su)")
s
```

Yes, a signature that tells that you have a signature.  

Anyway, good references:
- https://man7.org/linux/man-pages/man3/sd_bus_message_append.3.html  
- https://dbus.freedesktop.org/doc/dbus-specification.html#type-system

## get property
There is the main way to get property value through D-Bus (`sd_bus_get_property`) and shorthands to help.  

| function         | info        |
| ---------------- | ----------- |
| `sd_bus_get_property` | Query for the property value |
| `sd_bus_get_property_trivial` | Get the property value |
| `sd_bus_get_property_string` | Get the string value  |
| `sd_bus_get_property_strv` | Get the vector of strings |

If you decide to use the main function (`sd_bus_get_property`), you will have to read the message saying the expected type.  

| function         | info        |
| ---------------- | ----------- |
| `sd_bus_message_read` | Read next field from message |
