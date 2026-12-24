# example 00
Server:  

- Connect to user D-Bus: `sd_bus_open_user`
- Register service name: `sd_bus_request_name`
- Process a request: `sd_bus_process`
- Wait for requests: `sd_bus_wait`
- Disconnect from D-Bus `sd_bus_unref`

Client:  

- Connect to user D-Bus: `sd_bus_open_user`
- Disconnect from D-Bus `sd_bus_unref`

## connect
There is many ways to connect to D-Bus:  

| function         | info        |
| ---------------- | ----------- |
| `sd_bus_open`    | Acquires a new bus connection |
| `sd_bus_default` | Acquires the bus connection of this thread |

The first time you call `sd_bus_default`, you create an object for connection, but calling again will always return the same object. This means that you save resource by reusing the same connection.  

While `sd_bus_open` will always create a new object, which would make every connection create it own resources.  

Which bus will take (user bus or system bus), depends of how the program were invoked. If you know which bus you want to take, you can make it clear with:  

| function         | info        |
| ---------------- | ----------- |
| `sd_bus_open_user` | `sd_bus_open` but return an user bus |
| `sd_bus_open_system` | `sd_bus_open` but return a system bus |
| `sd_bus_default_user` | `sd_bus_default` but return an user bus |
| `sd_bus_default_system` | `sd_bus_default` but return a system bus |

There is functions that let you include a description:  

| function         | info        |
| ---------------- | ----------- |
| `sd_bus_open_with_description` | `sd_bus_open` but with description parameter |
| `sd_bus_open_user_with_description` | `sd_bus_open_user` but with description parameter |
| `sd_bus_open_system_with_description` | `sd_bus_open_system` but with description parameter |

Note that there is no option for `sd_bus_default` with description. This description can be used any time during D-Bus, to help describe (e.g. during logging, initialization, ...).  

There is options to connect to another machine (computer/virtual machine/container):  

| function         | info        |
| ---------------- | ----------- |
| `sd_bus_open_system_remote`    | `sd_bus_open_system` but connect to a remote machine system bus |
| `sd_bus_open_system_machine` | `sd_bus_open_system` but connect to the local machine system bus |
| `sd_bus_open_user_machine` | `sd_bus_open_user` but connect to the local machine user bus |

While `sd_bus_open_system_remote` use `ssh` to connect to an remote machine, the others two functions are used to connect to virtual machine or containers locally.

## disconnect
There is no disconnect function, it disconnect itself when no other object reference it. We are talking about C so you have to control the reference counting yourself:  

| function         | info        |
| ---------------- | ----------- |
| `sd_bus_ref`     | Increase reference counting |
| `sd_bus_unref`   | Decrease reference counting |

When you create the connection with `sd_bus_open`/`sd_bus_default`, it already give you the object with the reference counting of 1. Consecutive calls to `sd_bus_default` increase the reference counting. This is way in our example we never call `sd_bus_ref`.  

But we still have to decrease when is not being used anymore, so we call `sd_bus_unref` at the end or when an error happens.

## register
Once you have connection to the bus, you can register your service and this can be sync/async:  

| function         | info        |
| ---------------- | ----------- |
| `sd_bus_request_name`       | Register service |
| `sd_bus_request_name_async` | Register service asynchronously |

And you can unregister at any moment with:  

| function         | info        |
| ---------------- | ----------- |
| `sd_bus_release_name`       | Unregister service |
| `sd_bus_release_name_async` | Unregister service asynchronously |

If you decide to do asynchronously, you will need to create a function to handle the response and pass to the function:  

```C
int message_handler(sd_bus_message *m, void *userdata, sd_bus_error *ret_error) {
    return 0;
}
```

## process

| function         | info        |
| ---------------- | ----------- |
| `sd_bus_process` | Processing one queued message |
| `sd_bus_wait`    | Wait for messages |

The return value from `sd_bus_process` is very important:  

- `== 0`: There was no message in queue
- `> 0`: A message was processed successufully
- `< 0`: An error happened

When zero happens, you need to wait for I/O on the bus connection by calling `sd_bus_wait` (letting the loop run when there is nothing queued is a waste of resource).
