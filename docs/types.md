## Primitive Types

### Unit

- unit

### Integral

- int8, int16, int32, int64
- word, half

### Floating Point

- flt32, flt64

### Pointers

- pointer: ptr
- slice: slc

### Aggregates

- tuples: [<ty>, <ty>, ..]
- unions: [<ty> | <ty> | ..]
- arrays: [N x <ty>]

Aggregates can be mixed. The binding order is arrays > unions > tuples

e.g. [16 x int8, flt64 | int64, int32]

### Generic

- meta

## Examples

### add

func @add (int, int) -> int
{
  %0 = add %in:0 %in:1
  ret %0
}

### generics

func @int.add (int, int) -> int
{
  %res = add %in:0 %in:1
  ret %res
}

type @T.AddendVtbl (type)
{
  (%in:0, %in:0) -> %in:0
}

type @Point (type) { %in:0, %in:0 }

func @add(%T meta, %vtbl val, %lhs val, %rhs val) -> val
{
  %vtbl.add = get ref %vtbl 0
  %res = call %vtbl.add 
}

func @add (%T type, %vtbl @T.AddendVtbl(%T), %lhs @Point(%T), %rhs @Point(%T)) -> @Point
{
  %x.0 = get %in:2 0
  %x.1 = get %in:3 0
  %y.0 = get %in:2 1
  %y.1 = get %in:3 1
  %vtbl.add = get %in:1 0
  %res.x = call %vtbl.add %x.0 %x.1
  %res.y = call %vtbl.add %y.0 %y.1

  %res = make @Point (%res.x %res.y)
  ret %res
}
