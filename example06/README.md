# example 06
Server:  

- Interface
	- modify `SD_BUS_PROPERTY`

Client:

- Nothing new

## read-only property
While using a method to get the value is great because you can add logic to it. Most of times properties just have the job of returning a value (no function execution is needed).  

In this cases you can disable using method by setting to `NULL`:  

```C
SD_BUS_PROPERTY(
	"age",
	"i",
	NULL, // No function to get value, so it will try to use void *userdata.
	0,		// Byte position of the value.
	SD_BUS_VTABLE_PROPERTY_CONST
),
```

We setted the byte position which our property value start, in our struct is right at the begining:  

```C
typedef struct userdata {
	int age;
	int height;
} UserData;
```
