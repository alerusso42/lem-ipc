# JSON_EXAMPLE
```json
{
	"number": 42,
	"double": 42.0,
	"bool": true,
	"string": "str",
	"array": [0, 1, 2],
	"object": {"number": 42, "double": 42.0},
	"null": null,
}
```
# PARSE
- Call object parsing by default

### Object parsing
1. MUST start with '{'. Save in a parse structure the counter of { symbols
2. ignore whitespace, read using big chunks
3. Must continue with '"', followed by some text and another '"'. '\' should be parsed separately
4. Then, a ':' should be present
5. Now, basing on the next char, separate parser should be triggered (see other parser section)
6. A ',' or a '}' should be present. If '}' is found, the object is closed
7. Repeat from 3.

### Array parsing
1. MUST start with '['. Save in a parse structure the counter of [ symbols
2. ignore whitespace, read using big chunks
3. If a special flag is on, arrays will store data directly, instead of jsonItem: 
if on, all elements MUST be of the same type, otherwise an error is generated.
4. Now, basing on the next char, separate parser should be triggered (see other parser section)
5. A ',' or a ']' should be present. If ']' is found, the array is closed
6. Repeat from 3.

#### array storage modes

For the array data storage, there are two selectable options:
- Homogeneous array mode: arrays directly store data;
- Eterogeneous array mode: arrays store t_jsonItem.
In Homogeneous mode, parsing a json with eterogeneous array leads to parsing error.

### Other parser
- ***Number***(0-9 chars): Must parse int, double, eN, infinite
- ***String***('"' char): The parser used in the 3. should be reused
- ***Array***('['): Array parsing section WITHOUT recursion
- ***Object***('{'): Object parsing section WITHOUT recursion
- ***Bool***(true/false): No edge cases, simple
- ***Null***(null): Repeat this section WITHOUT recursion
*Bool, Null, infinite should be parsed as special string cases and then handled*

# DATA STRUCTURES
Two public data structures are provided: 
- *t_json* (object data struct)
- *t_jsonItem* (values data structure).

### t_json data struct
Under the hood, json objects use the htable module to implement string key-value pairs.
```c
typedef struct s_json
{
	t_htable	*tb;
	int32_t		mask;
}		t_json;
```

### t_jsonItem data struct
Every value is a t_jsonItem, storing a type from the enum e_json.
```c

enum e_json
{
	JSON_NUMBER,
	JSON_DOUBLE,	
	JSON_BOOL,
	JSON_STRING,
	JSON_OBJECT,	
	JSON_NULL,
	JSON_ARRAY,
	JSON_NUM_TYPES
};

typedef struct s_jsonItem
{
	int32_t		mask;//from enum e_json and other info
	union json_data	
	{
		int64_t		n_int;
		double		n_double;
		bool		n_bool;
		t_str		*str;
		t_json		*object;
		t_jsonItem	*array_items;
		int64_t		*array_int;
		double		*array_double;
		bool		*array_bool;
		t_str		*array_str;
		t_json		*array_object;
	}				data;
}		t_jsonItem;
```

# PUBLIC FUNCTIONS
1. ***jsonParse***: Parse a json text data
2. ***jsonStringify***: Convert json data to text data
3. ***jsonGetData***: get data from a jsonItem
4. ***jsonGet\****: get other data from the json object
5. ***jsonOpt\****: set json opt (data ownership and so on)
6. ***jsonFree***: free a json object

```c
//1. jsonParse
bool	___jsonParse_fd(t_json *json, int fd);
bool	___jsonParse_file(t_json *json, const char *path);
bool	___jsonParse_str(t_json *json, t_str *str);
#define jsonParse(ptr, source)	generic((source), ...)
//2. jsonStringify
bool	___jsonStringify_fd(t_json *json, int fd);
bool	___jsonStringify_file(t_json *json, const char *path);
bool	___jsonStringify_str(t_json *json, t_str *str);
#define jsonStringify(ptr, source)	generic((source), ...)
//3. jsonGetData
//	get from t_json with a key
bool	___jsonGetDataObj_item(t_json *json, t_jsonItem *item, const char *k);
bool	___jsonGetDataObj_int(t_json *json, int64_t *n_int, const char *k);
bool	___jsonGetDataObj_double(t_json *json, double *n_double, const char *k);
bool	___jsonGetDataObj_bool(t_json *json, bool *n_bool, const char *k);
bool	___jsonGetDataObj_string(t_json *json, t_str *string, const char *k);
bool	___jsonGetDataObj_object(t_json *json, t_json *object, const char *k);
bool	___jsonGetDataObj_array_item(t_json *json, t_jsonItem **item, const char *k);
bool	___jsonGetDataObj_array_int(t_json *json, int64_t **arr_int, const char *k);
bool	___jsonGetDataObj_array_double(t_json *json, double **arr_double, const char *k);
bool	___jsonGetDataObj_array_bool(t_json *json, bool **arr_bool, const char *k);
bool	___jsonGetDataObj_array_string(t_json *json, t_str **arr_str, const char *k);
bool	___jsonGetDataObj_array_object(t_json *json, t_json **arr_object, const char *k);
bool	___jsonGetDataObj_raw(t_json *json, void *ptr, const char *k);
//	get from a t_jsonItem
bool	___jsonGetDataItem_int(t_jsonItem *item, int64_t *n_int);
bool	___jsonGetDataItem_double(t_jsonItem *item, double *n_double);
bool	___jsonGetDataItem_bool(t_jsonItem *item, bool *n_bool);
bool	___jsonGetDataItem_string(t_jsonItem *item, t_str *string);
bool	___jsonGetDataItem_object(t_jsonItem *item, t_json *object);
bool	___jsonGetDataItem_array_item(t_jsonItem *item, t_jsonItem **arr_item);
bool	___jsonGetDataItem_array_int(t_jsonItem *item, int64_t **arr_int);
bool	___jsonGetDataItem_array_double(t_jsonItem *item, double **arr_double);
bool	___jsonGetDataItem_array_bool(t_jsonItem *item, bool **arr_bool);
bool	___jsonGetDataItem_array_string(t_jsonItem *item, t_str **arr_str);
bool	___jsonGetDataItem_array_object(t_jsonItem *item, t_json **arr_object);
bool	___jsonGetDataItem_raw(t_json *json, void *ptr, const char *k);
#define ___jsonGetDataOverloadType(Obj_, Item_, NAME, ...)	NAME
#define jsonGetData(...)	\
	___jsonGetDataOverloadType(__VA_ARGS__, ___jsonGetObj, ___jsonGetItem)(__VA_ARGS__)
#define ___jsonGetObj(json, T, key)	generic((T), ...)
#define ___jsonGetItem(json, T)		generic((T), ...)
//4. jsonGet*
int		jsonGetType(t_jsonItem *json);//from enum e_json
//5. jsonOpt
void	___jsonOptOwnershipItem(t_jsonItem *json, bool is_external);//by default is internal
void	___jsonOptOwnershipObj(t_json *json, bool is_external);//valid for this obj and inner-obj
#define jsonOptOwnership(T, toggle)	generic((T), ...)
//6. jsonFree
void		jsonFree(t_json *json);
```

# DATA OWNERSHIP

All data are owned and should be free to jsonFree. This behaviour may be changed with 
***jsonOptOwnership***:
- On Items: default every item is freed with jsonFree. Setting its owness changes this.
- On Objects: same as Items, and applies for every lower nodes.