# example 01
Server:  

- Setup interface
	- `SD_BUS_VTABLE_START`
	- `SD_BUS_VTABLE_END`
- `sd_bus_add_object_vtable`
- `sd_bus_slot_unref`

Client:

- Nothing new

## overview
In this example we created an empty interface (no property, no method, no signal) and added to our object.  

After running the server you should be able to find it when running `busctl --user`:  

```
NAME                                          PID PROCESS         USER       CONNECTION    UNIT              SESSION DESCRIPTION
com.thiagola92                               6840 main            thiagola92 :1.105        user@1000.service -       -
```

Also possible to check it objects with `busctl --user tree com.thiagola92`:  

```
└─ /Manager
```

And last, check it interfaces with `busctl --user introspect com.thiagola92 /Manager`:  

```
NAME                                TYPE      SIGNATURE RESULT/VALUE FLAGS
Manager.Listener                    interface -         -            -    
org.freedesktop.DBus.Introspectable interface -         -            -    
.Introspect                         method    -         s            -    
org.freedesktop.DBus.Peer           interface -         -            -    
.GetMachineId                       method    -         s            -    
.Ping                               method    -         -            -    
org.freedesktop.DBus.Properties     interface -         -            -    
.Get                                method    ss        v            -    
.GetAll                             method    s         a{sv}        -    
.Set                                method    ssv       -            -    
.PropertiesChanged                  signal    sa{sv}as  -            - 
```

It probably created with other 3 interfaces by default ([read more at D-Bus specification](https://dbus.freedesktop.org/doc/dbus-specification.html#standard-interfaces-properties)):  

- org.freedesktop.DBus.Introspectable
- org.freedesktop.DBus.Peer  
- org.freedesktop.DBus.Properties

## interface
We create an interface by creating an array with a bunch of macros and adding to the interface. The two more important are:  

| macro            | info        |
| ---------------- | ----------- |
| `SD_BUS_VTABLE_START` | Declare the start of the virtual table |
| `SD_BUS_VTABLE_END`   | Declare the end of the virtual table |

## add to object
Add attributes (properties/methods/signals) to an interface from an object.  

| function         | info        |
| ---------------- | ----------- |
| `sd_bus_add_object_vtable` | Add attributes to an object |

It's very important to understand that you are adding attributes to an interface and not declaring an interface.  

This means that you could call it again and add new properties/methods/signals too it. If you know Rust, you can think of interfaces like traits.

## slot
It is also an reference couting object, so you have to reduce when it not used anymore.  

It is created during the step of adding a virtual table to the object.
