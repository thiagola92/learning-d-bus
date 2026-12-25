# example 06
Server:  

- Interface
	- modify `SD_BUS_PROPERTY`

Client:

- Nothing new

## read-only property
In this example we switched the order, so the `age` is not at the start:  

```C
typedef struct userdata {
	int height;
	int age;
} UserData;
```

We could calculate the position of age and put in the `SD_BUS_PROPERTY` call, but there is a macro to help it that: `offsetof`.

```C
SD_BUS_PROPERTY(
	"age",
	"i",
	NULL, // No function to get value, so it will try to use void *userdata.
	offsetof(UserData, age), // Get the byte position of the field "age" in the struct "UserData".
	SD_BUS_VTABLE_PROPERTY_CONST
),
```
