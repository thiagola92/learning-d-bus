# example 13
Server:  

- Interface
	- `SD_BUS_METHOD` simplified
	- `SD_BUS_SIGNAL`

Client:

- `sd_bus_call_method` to get returned value

## server signal
Creating a signal is simple but we needed to add somethings so we can test it later:

- A method so we can force the signal happen
- Pass bus as `void* userdata` so our method can access it later

## client signal
Listening to a signal is nothing more than giving a function to be called when the signal happen. Of course, we maitain the method call so we can trigger ourselfs.

## ending
I think that we got over most of the subjects! We can always explore more variation of the signal/method but the main point was made. Have a great day!
