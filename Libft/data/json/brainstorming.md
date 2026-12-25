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
2. ignore whitespace, read using get next line
3. Must continue with '"', followed by some text and another '"'. '\' should be parsed separately
4. Then, a ':' should be present
5. Now, basing on the next char, separate parser should be triggered (see other parser section)
6. A ',' or a '}' should be present. If '}' is found, the object is closed
7. Repeat from 3.

### Array parsing
1. MUST start with '['. Save in a parse structure the counter of [ symbols
2. ignore whitespace, read using get next line
3. All elements MUST be of the same type. If they are not, Array is converted in a object*
4. Now, basing on the next char, separate parser should be triggered (see other parser section)
5. A ',' or a ']' should be present. If ']' is found, the array is closed
6. Repeat from 3.

#### Array object conversion
Arrays are converted in objects when two different items types are put, and one of the following conditions occur:
- Arrays, objects are inside;
- A string/null type are put inside a numeric types array(number, double), or viceversa.
When a double is put inside a number/bool array, all values are converted to double.
This happen respecting a hierarchy: double > int > bool > null
Bool are converted to numbers. Null is converted to 0.
Same happens with strings: string > bool > null

### Other parser
- ***Number***(0-9 chars): Must parse int, double, eN, infinite
- ***String***('"' char): The parser used in the 3. should be reused
- ***Array***('['): Array parsing section WITHOUT recursion
- ***Object***('{'): Object parsing section WITHOUT recursion
- ***Bool***(true/false): No edge cases, simple
- ***Null***(null): Repeat this section WITHOUT recursion
*Bool, Null, infinite should be parsed as special string cases and then handled*
