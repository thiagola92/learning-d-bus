# example 08
Server:  

- Interface
	- `SD_BUS_WRITABLE_PROPERTY`
	- `SD_BUS_VTABLE_UNPRIVILEGED`

Client:

- `sd_bus_set_property`

## writable property
The big difference is that `SD_BUS_WRITABLE_PROPERTY` contains a parameter so you can give a "set" function to be called when setting the value of the property. But we will pass `NULL` to let D-Bus create the defaults getter and setters, so we can just use `void *userdata` as reference like we did before.

Also important that we are not using `SD_BUS_VTABLE_PROPERTY_CONST` anymore because the value can be changed. We will use `SD_BUS_VTABLE_UNPRIVILEGED` which will let us change the value (note we could adjust the privilege but we will let the default).

If you open the server and run `busctl --user introspect com.thiagola92 /Manager` you should see the value of `6`:  

```bash
NAME                                TYPE      SIGNATURE RESULT/VALUE FLAGS   
Manager.Listener                    interface -         -            -       
.age                                property  i         6            writable
```

After executing the client, the value should change to `7`.

## set property
In the client you will probably notice that we moved the get and set logic to new functions. Why? To show before and after we would need to do:  

- get age
- set age
- get age

So to avoid repetition we decide that it's already time to move to different functions.
