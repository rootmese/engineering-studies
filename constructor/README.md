# Constructor Inline Header

This project provides a `constructor.h` header that implements two data structures (`_b` and `_c`) with create and destroy routines embedded as `static inline`.

## How it works

- `struct _a` describes a managed field with a memory state (`STACKED_P`, `MALLOCED_P`, `INSTANCE_P`, `ERROR_p`).
- `struct _b` maintains three pointer fields (`_p0`, `_p1`, `_p2`) and a pair of functions:
  - `new_p` to allocate or assign data to the correct field
  - `delete_p` to free or reset each field properly
- `struct _c` contains a field `_p0` and a pointer to `struct _b` (`_b0`).
- Allocation with `new_struct_c()` automatically creates an internal `struct _b` instance and marks the reference as `INSTANCE_P`.

## Usage

Include the header in your source code and call the functions directly.

```c
#include "constructor.h"
#include <stdio.h>
#include <string.h>

int main(void)
{
    struct _c *obj = new_struct_c();
    if (!obj)
        return 1;

    /* Assign a stacked string to the _c field */
    obj->_p0 = obj->new_p(obj, (u_char *)"My Name:", 0, &obj->_p0);

    /* Assign strings to _b0 */
    obj->_b0->_p0 = obj->_b0->new_p(obj->_b0, (u_char *)"Alessandro", 0, &obj->_b0->_p0);
    obj->_b0->_p1 = obj->_b0->new_p(obj->_b0, 0, 6, &obj->_b0->_p1);
    memcpy(obj->_b0->_p1, "Gomes", 6);
    obj->_b0->_p2 = obj->_b0->new_p(obj->_b0, 0, 9, &obj->_b0->_p2);
    memcpy(obj->_b0->_p2, "Silveira", 9);

    printf("%s\n\t%s %s %s.\n", obj->_p0, obj->_b0->_p0, obj->_b0->_p1, obj->_b0->_p2);

    delete_struct_c(obj);
    return 0;
}
```

## Notes

- `new_p` accepts a `_d` data pointer. If `_d` is non-null, the field receives a "stacked" value.
- If `_d` is null and `__siz` is greater than zero, the function allocates memory with `malloc`.
- `delete_struct_c()` and `delete_struct_b()` properly free all allocated data and instances.

## Files

- `constructor.h`: inline implementation of constructor/destructor routines.
- `NsVHy7ug.c`: original usage example with a `main` test.

## License

This project is licensed under the GNU General Public License v3.0.
