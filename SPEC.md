# The hkl language specification

This is the definition of hkl: the language, its standard library, and the compiler
`hklc`, which turns a program into LLVM IR and has clang build it. Each release of hkl
comes with the specification of its language. `hklc run hello.hkl` builds a program
and runs it; "The compiler" has all the commands.

## Purpose

hkl stands for Hyper Kepler Language. The name is written `hkl`.

hkl should feel like C, with the memory model and ideas that made Rust
successful. It is a compiled, statically typed systems programming language.

Guiding rules:

- Small and explicit: no hidden allocation, no exceptions, no implicit copies of owning values.
- Memory safe outside `unsafe`: no use-after-free, no double free, no aliased mutation.
- Keywords over sigils (`ref`, `borrow`, `move` instead of `&`, `&mut`).
- Declarations are type-first, as in C.

## Lexical rules

- Type names start with an uppercase letter; values, functions and modules start lowercase.
  Built-in types (`int`, `float32`, `failable`, ...) are keywords. This keeps `Foo<Bar> x`
  unambiguous against `a < b > c`.
- Statements end with `;`. `if`, `while`, `for`, `switch`, `unsafe` and `{ }` need no
  `;` when used as a statement.
- Comments: `// line` and `/* block */`.
- A source file is UTF-8. A byte order mark at its start (which Windows PowerShell
  writes) is skipped.
- Paths use `::` (`Shape::Circle`, `std::io`).
- `@` stands before the name of an annotation: `@json(name = "port")` (see "Annotations").
- All keywords are reserved, so `new`, `type`, `heap`, `stack`, `by`, `with`, `auto`, `in`,
  `public`, `private`, `null`, `when`, `annotation`, `has` and the mode words cannot be used as names. Construction is always `new T(...)`.
- Operators: `+ - * / %`, `== != < > <= >=`, `&& || !`, `& | ^ ~ << >>`, `as`,
  `= += -= *= /= %=`, unary `*` to reach what a `ptr<T>` or a `heap<T>` points at.
- Strings use `"..."` with `\n \t \r \0 \\ \" \' \xNN \u{...}` and cannot span lines.
  Characters use `'x'`.
- `a..b` is a range.

## Primitive types

| Kind | Types | Notes |
|---|---|---|
| Signed integers | `int8`, `int16`, `int32`, `int64` | `int` means `int64` |
| Unsigned integers | `uint8`, `uint16`, `uint32`, `uint64` | |
| Floats | `float16`, `float32`, `float64` | `float` means `float64` on all platforms; `float128` and `float256` are reserved names, and a program that uses them is rejected |
| Other | `bool`, `char` (Unicode scalar), `void` | |

- No implicit narrowing conversions; use `as`.

```
int a = 3.0e30 as int;      // 9223372036854775807, the largest `int`
uint8 b = -1.5 as uint8;    // 0
int c = nan as int;         // 0
int d = -2.9 as int;        // -2: the fraction is dropped
```

- `as` from a float to a whole number drops the fraction. A value that does not fit
  the type becomes the nearest number that does: the largest or the smallest. NaN
  becomes 0. This is the same in every build.

```
void set(borrow int x) { x = 5; }
mut int32 small = 1;
set(borrow small);          // error: expected `borrow int`, found `borrow int32`
int32? maybe = 5;
int? wider = copy maybe;    // error
int widened = copy small;   // fine: a number on its own is widened
```

- A whole number widens to a larger type of the same kind on its own. Inside another
  value (`T?`, `T!E`, a tuple, an array, the arguments of a generic type) and behind a
  reference, a slice, a `heap` or a `ptr`, the types have to be the same: the value is
  used where it is and nothing converts it. A number or `none` written out still takes
  the type it is wanted as.
- Implicit conversions: a `T` becomes a `T?` or `T!`, and a number widens to a larger type
  of the same kind (`int32` to `int64`). Everything else needs `as`.
- Widening keeps the kind: signed to larger signed, unsigned to larger unsigned, float to
  larger float. `uint8` to `int` needs `as`.
- Numeric literals adapt to the type they are used with: a whole-number literal fits
  any integer or float type; a decimal literal fits any float type.

```
uint8 top = 255;
int8 low = -128;
uint8 over = 300;                // error: 300 does not fit in a `uint8`, which holds 0 to 255
uint32 all = -1;                 // error: -1 does not fit in a `uint32`, which holds 0 to 4294967295
int8 bits = 0xFF;                // error: 255 does not fit in an `int8`, which holds -128 to 127
int8 meant = 0xFF as int8;       // -1: `as` says what becomes of it
float32 far = 1e40;              // error: 1e+40 does not fit in a `float32`, ...
```

- A number written out must fit the type it takes, wherever it takes it: a variable
  declared with its type, an assignment and `+=` and the other `op=`, an argument, a
  `return`, a field, an element of an array and a part of a tuple (also inside
  others), a branch of an `if` or a `switch by` whose value is used, a case of a
  `switch by`, the other side of an operator (`level == 300`, `level + 300`), a range
  or an array that a `for` loop goes through, a key in `map[key]`, and a generic
  argument that the wanted type settles (`List<uint8> bytes = List::of([1, 300]);`).
  One that does not fit is an error at the number, which says what the type holds.
  The `-` in front is part of the number: `int8 low = -128;` fits, `uint32 all = -1;`
  does not.
- Only the value counts, however it is written: `0xFF` is 255 as `255` is, so `int8
  bits = 0xFF;` is an error, and `0xFF as int8` says that the bits are meant.
  `0xFFFFFFFFFFFFFFFF` fits a `uint64` and not an `int`.
- A number written out that nothing gives a type is an `int`, and must fit one like
  any other: in `(ref List::of([0xFFFFFFFFFFFFFFFF])).len()`, as the argument of a
  generic function whose parameter nothing settles, or as `{0x8000000000000000}` in
  a `format`, it is an error ("18446744073709551615 does not fit in an `int`, ...").
- Arithmetic made only of whole numbers written out and whole-number constants is
  worked out when the program is compiled, as the value of a constant is, and is the
  number it comes to: the operators are `+ - * / % << >> & | ^`, `~` and `-` in
  front, with parentheses. What it comes to must fit the type it takes, as a single
  number must, and is reported where the arithmetic is written: `uint8 sum = 200 +
  100;` is an error ("300 does not fit in a `uint8`, which holds 0 to 255"), as are
  `uint8 none_left = 1 - 2;`, `uint8 bits = ~0;` (-1) and `int top = 1 << 63;`.
  Only the result counts, not what the arithmetic passes through: `int64 half =
  (9223372036854775807 + 1) / 2;` is 4611686018427387904.
- `~` and `&`, `|`, `^` work on such numbers as on their bits with as many ones in
  front as a negative number needs: `~0` is -1, `-1 & 0xFF` is 255, so `uint8 low =
  ~0 & 0xFF;` fits. `>>` keeps the sign: `-16 >> 2` is -4. `/` cuts off towards
  zero, and `%` has the sign of the number divided: `-17 / 5` is -3, `-17 % 5` is -2.
- With a constant in it, the arithmetic has the type of the constant, and what it
  comes to must fit that type: with `const uint8 top = 255;`, `top - 1` is a
  `uint8`, and `top + 1` is an error. Constants of two types do not make such
  arithmetic; there the types must agree, as for any values. For `<<` and `>>` the
  type is that of the number shifted.
- A division by zero in such arithmetic is the error "this divides by zero", and a
  number that does not fit in 64 bits, whatever type it would take, is an error too
  ("18446744073709551616 does not fit in 64 bits"). A shift by a negative number of
  places or by 64 or more is the error of any shift by too many places.
- Arithmetic with anything else in it, as a variable, a character written out, a
  decimal number or a call, is worked out when the program runs, and stops it when
  the result does not fit its type (see "Whole numbers that do not fit").
- A float type holds the numbers that are nearer to its largest number than to
  infinity: up to about 3.4e38 for a `float32`, 65504 for a `float16`. A number
  written out beyond that is an error, as `float32 far = 1e40;` and `float16 h =
  70000;` are, and one too large for a `float` is an error where it is written. A
  number that a float type keeps only nearly, as `0.1`, is not one that does not fit.
- `as` is how a program says what becomes of a number that does not fit: `300 as
  uint8` keeps the low bits (44), `-1 as uint32` is 4294967295, and `(200 + 100) as
  uint8` is 44 as well. A constant made of numbers written out and arithmetic is
  worked out when the program is compiled, and its value must fit its type (see
  "Constants and type aliases").
- `as` converts between numbers, a `char` to a whole number, a `uint8` or a
  character written out to a `char`, a whole number to `char?` (`none` for a number
  that is no character), `bool` to a whole number, between pointers and whole
  numbers, a variant of an enum with numbers to a whole number, a whole number to
  `Kind?` of such an enum (`none` when no variant has the number), and between an
  `extern function<...>` and a `ptr<...>`. A generic parameter is neither side of
  `as`: what it does depends on the type. For numbers the bound `Number` has
  `from_int`, `from_float` and `to_float`.
- Integer overflow traps in debug builds.

- A character written out, like `'a'`, can stand where a whole number is wanted; it is
  then the number of the character: `uint8 b = 'a';`, `b == '"'`, `b - '0'`,
  `const uint8 quote = '"';`, and as a case of a `switch by` over a number. For the
  8-bit types it has to be a character that is a single byte in a text, so `'é'` does
  not fit a `uint8`. This is for working with the bytes of a text. A value of type
  `char` is not a number; it is turned into one with `as`.

```
char a = byte as char;                 // every `uint8` is a character
char b = 0x2603 as char;               // a number written out is checked
char? c = code as char?;               // `none` for a number that is no character
char d = unsafe { code as char; };     // the program knows it is one
```

- A character is a number up to 0x10FFFF that is not one from 0xD800 to 0xDFFF.
  A number becomes a `char` with `as` when it is a `uint8` or a number written out
  that is a character ("55296 is not a character").
- Any other whole number may be none: `as char?` gives the character, or `none`.
  Where the program knows the number is a character, `as char` inside `unsafe` is
  the same without the check.

## Compound types

- `String`: owned UTF-8 text. `str`: borrowed view.
- `T[N]`: fixed-size inline array. `T[]`: borrowed slice. `List<T>`: growable list.
- `ptr<T>`: raw pointer, usable only in `unsafe`.
- `heap<T>`: owning pointer to a heap allocation.

## Type declarations

```
type Vec2 {
    float32 x;
    float32 y;
}

enum Shape {
    float32 Circle,               // payload type first, then variant name
    Vec2 Rect,
    Empty,                        // no payload
    (float32, float32) Ellipse,   // several values
}

type List<T> { ... }
```

- Each enum variant is a type in its own right (`Shape::Circle`).

```
enum Result { Success = 0, NotReady = 1, Timeout, ErrorOutOfHostMemory = -1, ErrorDeviceLost = -4 }
enum Usage: uint8 { Plain = 1, Cube = 200 }

int32 code = Result::Timeout as int32;          // 2
Result? found = code as Result?;                // the variant with that number, or `none`

extern "C" {
    Result wait_until_idle(copy ptr<uint8> queue);   // a C enum, by value
}
```

- An enum whose variants carry nothing can choose a number for each variant:
  `NotReady = 1`. The number is written out (`4`, `-1`, `0x10`); a constant is not
  taken there.
- A variant without a number is one more than the variant before it, as in C. The
  first is 0.
- The numbers are `int32`, which is what an enum is in C. Another type of whole number
  is written after the name: `enum Usage: uint8 { ... }`, `enum Big: uint64 { ... }`.
  It is written as the number type itself, not an alias. An enum that names a type but
  no numbers counts 0, 1, 2, ...
- Every variant has a number of its own, and the number fits the type. C allows two
  names for one number; in hkl the second name is left out, because a `switch by` tells
  the variants apart by their numbers.
- An enum whose variants carry something has no numbers: a variant with a payload and
  `= number` in one enum is an error. An enum with numbers has no generic parameters.
- `variant as int32` gives the number of the variant. Any type of whole number can be
  asked for; `as` then converts the number as it converts numbers.
- `number as Result?` gives the variant that has this number, or `none` when no variant
  has it, also when the number does not fit the type of the enum's numbers. `number as
  Result` without `?` is an error, since the number may be none of the variants. An
  enum without numbers has neither. A number written out with a `-`
  (`-4 as Result?`), or worked out (`(0 - 4) as Result?`), is negative; one written
  out without a `-` is never negative, also when it is larger than `int64` holds.
- `==` and `!=` compare the numbers. `<` is not given: the numbers of an enum are names,
  not an order. `(a as int32) < (b as int32)` says that it is the numbers that are
  compared.
- `switch by`, `Show` and `Hash` through `auto`, and every other use of an enum work as
  for any enum.
- A value of such an enum may hold a number that is none of its variants: C may give
  one, as a result or in a field it filled, for example a newer library with a new
  result. Such a value is not a mistake of the program and nothing about it is
  undefined: it is equal to no variant, `as int32` gives its number, `variant_name` is
  empty for it (so `Show` writes `Result { }`), and a `switch by` takes its `default`
  arm. So a `switch by` over an enum with numbers needs a `default` arm, also when it
  names every variant, and so does one over a `Result?` that looks into the `some`. For
  the same reason such an enum cannot be `dynamic<...>`.
- Across `extern "C"` an enum with numbers goes as its number: as a parameter, as a
  result and after `...`, where it is widened as C widens a number. As a field it has
  the size and alignment of its number, so a `type` with such fields is laid out as
  the C struct with those fields.
- Flags stay numbers. `Sampled | Storage` is none of the variants, so a set of flags is
  not an enum value; flags are constants of an alias of a whole number:
  `type ImageUsage = uint32; const ImageUsage sampled = 4;`. The type of number of an
  enum is there for C enums that are not `int`, and for fields that C keeps in a
  `uint8_t` or a `uint64_t`.

### How a type is laid out

```
type Header pack 1 {           // C's #pragma pack(1), or __attribute__((packed))
    uint8 tag;
    uint32 size;               // at byte 1
    uint16 kind;               // at byte 5: 7 bytes in all, aligned to 1
}

type Context align 16 {        // C's _Alignas(16), __declspec(align(16))
    uint64[154] registers;
}

type Wire pack 2 align 8 {     // both: `pack` comes first
    uint8 kind;
    float64 value;             // at byte 2
}
```

- A `type` is laid out as C lays out a struct: its fields in the order they are
  written, each at the next place that is a multiple of its alignment; the whole is
  aligned as its most aligned field, and as large as a multiple of that. A number is
  aligned to its size, a pointer to 8, an array as its elements.
- `pack N` after the name of the type aligns no field to more than N bytes, as C's
  `#pragma pack(N)` does; `pack 1` is C's `__attribute__((packed))`. `align N` aligns
  the type to N bytes, as `_Alignas(N)` on a struct of C, `__attribute__((aligned(N)))`
  or `__declspec(align(N))` do, and its size grows to a multiple of N. N is 1, 2, 4, 8
  or 16. The two are words only there: elsewhere `pack` and `align` are names.
- `align` raises the alignment and never lowers it: `align 2` on a type with an
  `int64` in it is an error. hkl aligns a type to at most 16 bytes, which is what
  memory from `malloc` is aligned to on every system hkl builds for; `align 32` is an
  error.
- A type with a field of a type that has `align` is aligned as that field, as in C.
  Every place that keeps a value is aligned so: a variable, a field, an element of a
  `List`, a `heap`, what an enum, a `T?`, a closure or a task holds.
- Only a `type` with fields and without generic parameters has `pack` or `align`. An
  enum is laid out as its number, or as a tag with room for what its variants carry.
- A packed type holds only what C has in a struct: numbers, `bool`, `char`, pointers,
  enums with numbers, `extern function<...>`, vectors, arrays of these and `type`s made
  of these that have no `drop`. A field of it may be at an address its type cannot be
  at, like `size` above at byte 1. Such a field is read, set with `=` and copied where
  it is, but no `ref` or `borrow` points at it or at a part of it: "a `ref` cannot
  point at `header.size`: it is a part of a packed type, so its address is only known
  to be a multiple of 1, and a `uint32` is at a multiple of 4". Copied into a variable
  it can be pointed at. `(ref header.size) as ptr<uint32>` gives its address, for C.
  A field whose place is a multiple of what its type needs, as a `uint8`, or an
  `int32` at byte 4 of a type with `pack 4`, can be pointed at as any other.
- `format` shows such a field from a copy, and in an `auto` method of a packed type
  `field.value` is a copy of the field.
- A packed type has no field of a type that asks with `align` for more than its
  `pack`: MSVC puts such a field where its alignment says, GCC and clang where the
  packing says, so C does not agree with itself about it.

## Variables and mutability

- Immutable by default; `mut` opts in.
- Only a `mut` variable can be assigned to or passed with `borrow`. A variable declared
  without a value (`int x;`) may be assigned later without `mut`.
- A name may not be declared twice in the same block; an inner block may reuse it.
- A parameter or a variable may have the name of a constant, a module-level variable
  or a function, also one that is imported: `void read(copy int32 tokenType)` next to
  `const int32 tokenType = 7;`. Where the parameter or variable can be seen, the name
  is it and the other is hidden: for a parameter that is the whole function, the types
  of its parameters and its result included, and for a variable the rest of its block.
  Elsewhere the name keeps its meaning. A closure sees its parameters, what it captures
  and everything at module level, so in its body and its types a variable of the
  function around it hides nothing unless it is captured. A number parameter is not
  hidden this way: it is nearer than a constant of its name, and no parameter or
  variable of its code takes its name.
- Module-level variables: `int limit = 10;`, `mut int counter = 0;`.
- `new T(args)` calls the constructor. It has nothing to do with allocation.
  `new T()` with no values makes every field of a type with the automatic constructor
  zero (see "Zero").
- A type without a constructor gets an automatic one that takes its fields in order.
- A custom constructor is a function named `new` in an `extend` block. It may fail:
  `Memory! new(copy int size) { ... }`, called as `new Memory(1024)?`.
- A custom constructor replaces the automatic one.
- A value can also be built field by field, by name: `Extent { width = 640; height =
  480; }`. Each field is given once, in any order, with a mode where it stores a
  variable (`name = move name;`, `text = ref text;` for a `ref` field). A field that
  is not given is zero (see "Zero"). Directly in the condition of `if`, `while` or
  `switch by` it needs parentheses.
- Inside the type's own `extend` blocks every field can be named. Elsewhere this is
  the automatic constructor with names, and it works where that one would: it names
  only fields this file may use (see "Modules and packages"), and a field it may not
  use is left out, which is only possible for a type that says `with Zero`. A type
  with a constructor of its own is made with `new` outside its `extend` blocks, so
  that nothing gets around what the constructor keeps true; one that says `with
  Zero` can be built field by field anywhere, since every field zero is a value of it
  and its fields could be set one by one after that anyway.
- The generic arguments can be left out where the values decide them, as for `new`:
  `Box { value = 3; }` is a `Box<int>`. Where they do not, they are written:
  `Box<int> { tag = 1; }`.

```
Vec2 a = new Vec2(1.0, 2.0);
mut int count = 0;
Image sky = Image { size = Extent { width = 640; height = 480; }; name = "sky"; };
Box<int> boxed = Box { value = 3; };
```

## Zero

```
type Memory {
    ptr<uint8> data;
    int size;
}

extend Memory {
    Memory new(copy int size) {
        return Memory { size = copy size; };   // info: `data` is not given: it is zero (a pointer to nothing)
    }
}

Vec2 origin = new Vec2();                       // info: these fields are not given, so they are zero: `x` (0) and `y` (0)

int count;
count += 1;                                     // info at `int count;`: `count` is used before it is given a value: it is zero (0)
```

- A value that the program does not give is zero. That happens in three places: a
  field that a value built field by field leaves out, every field of `new T()` with no
  values, and a variable declared without a value that is used before it is given
  one.
- The compiler says so each time with an info (see "The compiler"): one for each
  value, naming every field that is left out and what its zero is. It is not a
  mistake, so it stops nothing.
- `new T()` with no values is only for a type with the automatic constructor. Some
  values but not all, as in `new Vec3(1.0)`, is still an error. In an `auto` method of
  an interface, `new Self()` is the zero of the type on purpose, and gives no info
  (see "`auto` for your own interfaces").
- `new` makes a value of a `type`. An enum is made of its variants: `new Mode()`, and
  `new Self()` where `Self` is an enum, are errors that say so.
- A variable that is given a value on every path before it is used is not zero: it
  gets no info and no code. One that is given a value on some paths only is zero on
  the others: `int picked; if flag { picked = 7; } return picked;` gives 0 when
  `flag` is false. Declared inside a loop, it is zero every time round.
- What zero is: 0 for a number, `false`, the character with number 0, the empty text
  for a `str`, the pointer to nothing for a `ptr<T>`, `none` for a `T?`, the empty
  slice for a `T[]`, every element zero for an array, every part zero for a tuple,
  every lane zero for a `Vector`, and every field zero for a `type`. The zero of an
  enum is its variant that is numbered 0 (`enum Mode { Off = 0, On = 1 }`). An
  `extern function<...>` that is not given is null, and a `live<T>` is one that no
  `invoke` has named yet.
- The empty `String`, `List`, `Map`, `Set`, `Deque` and `Bytes` are their zeros.

```
extend Extent with Zero { }
Extent none = new Extent();        // no info: `Extent` means its zero
```

- A `type` that has a constructor of its own, or fields that the code where the value
  is made may not use, has no zero: what its constructor does would be left out.
  Inside its own `extend` blocks, where it is built field by field anyway, the first
  of those has one.
- A type says with the built-in interface `Zero` that every field zero is a value it
  means: `extend Extent with Zero { }`, `extend<T> List<T> with Zero { }`. Then it has
  that zero even with a constructor of its own or hidden fields, and a value of it
  that is left out is zero without an info: a field not given, `new T()` with no
  values, a variable read before it is set. `String`, `List`, `Map`, `Set`, `Deque`,
  `Bytes` and `live<T>` mean their zero.
- What is inside such a type is part of its zero: `return Extent { width = 640; };`
  gives no info for the fields it leaves out. For a type that does not say it, the
  info names only the fields whose types do not say it (an array counts as its
  elements); if none are left, there is no info.
- `with Zero` is checked where it is written. Every field must have a zero as seen
  from there, an enum without numbers needs a variant numbered 0, and a field that is
  a generic `T` needs `extend<T: Zero> Box<T> with Zero { }`. Only a `type` or an
  `enum` says it, and only for all its generic arguments. Only the package that
  declares a type says `with Zero` for it: a program cannot give `Shared<T>` of the
  standard library a zero. A type that is not declared (a number, `T?`, a slice)
  belongs to the standard library.
- An enum with numbers may hold any number of its type (a `switch` over it needs
  `default`), so one that says `with Zero` has the number 0 as its zero even when no
  variant has it: `enum Driver: int32 { Proprietary = 1, Open = 2 }` with
  `extend Driver with Zero { }`. That is what C leaves in a structure it fills.
- Numbers, `bool`, `char`, `str`, pointers, `T?`, slices and tuples keep their info:
  that such a value was left out is what the info is for.
- As a bound, `T: Zero` takes every type that has a zero, whether it says so or not.
  A `T` with that bound that is read before it is set is the zero of `T`, with an info.
- No zero have: a `heap<T>` and a `ref` or `borrow` (they always point at a value), a
  `T!` (it holds a value or an error, and neither is the obvious one), a function
  value and a `routine function<...>` (they can always be called), a `Task<T>` (the
  handle of a task that was started), a `group` (made where it is declared), a
  generic parameter `T` without the bound `T: Zero` (it may be any of these), a
  `dynamic<...>`, an enum that has no variant numbered 0 and does not say `with Zero`
  (also one whose variants are not numbered: its first variant is not taken for its
  zero), and a type that has
  a field or an element or a part without one. Leaving out such a value is an error
  that says why, as in "`boxed` must be given: `heap<int>` always points at a value,
  so it has no zero", and so is using such a variable before it has a value.
- The zero is made by setting the memory of the value to zero: `new Grid()` of a big
  `type` is one `memset`, however many fields it has.

## Constants and type aliases

```
const int width = 4;
const int cells = width * 8;
const str greeting = "hi";

type Grid = int[cells];
type Compare = function<bool(ref int, ref int)>;
type Pair<T> = (T, T);

type VkFormat = int32;
const VkFormat undefined = 0;
```

- `const Type name = value;` is a module-level value that is worked out when the
  program is compiled. Its type is a number, `bool`, `char`, `str`, `ptr<T>` or
  `extern function<...>`, or an alias of one of those. The value is made of literals,
  other constants, arithmetic, comparisons and `as`. A value that calls a `compile`
  function, and a constant that is an array, a tuple or a value of a `type` or an
  `enum`, are worked out by running code (see "Compile-time functions"); anything
  else, like a call of another function, is an error. A value that does not fit the
  declared type is an error too: `const uint8
  sum = 200 + 100;` ("300 does not fit in a `uint8`, which holds 0 to 255"), and
  `const float32 huge = 1e40;`.
- A `const` may also be declared in a function or a block: `const int k = twice(21);`.
  It is worked out when the program is compiled exactly like a module-level one: the
  same types and values, the same errors, the same limits of a run. Its value may use
  the constants of the module and the constants declared before it in the function,
  and works wherever a constant does (the length of an array, `[value; count]`, a
  number argument, a pattern). It is seen from its declaration to the end of its
  block, and is declared once in it, like a variable; an inner block may declare its
  name again, as a constant or a variable, and hides it there. It cannot use a
  variable or a parameter around it, also `self` or a variable that hides a constant:
  "the constant `k` cannot use `n`: a constant is known when the program is compiled,
  and `n` is known only while it runs". In a generic function it is one value for
  every use of the function, so it cannot use the function's generic parameters or
  `Self` ("the constant `k` cannot use `T`: a constant declared in a generic function
  is one value for every use of the function, and `T` differs from one use to
  another"). A `compile` function may declare constants too.
- With an alias as its type, also an alias of an alias (`const VkFormat undefined =
  0;`), the constant has the type the alias stands for, so `undefined` is an `int32`
  like any other, and works wherever a constant does: in arithmetic, as a pattern, as
  the length of an array. The value must fit that type: `const Small too_large =
  256;` with `type Small = uint8;` is an error. An alias of anything else, as of a
  `type` or an array, is the error "a constant is a number, a `bool`, a `char`, a
  `str`, a `ptr<T>` or an `extern function<...>`".
- A constant that is a `ptr<T>` or an `extern function<...>` is a whole number made one
  with `as`, or `null<T>`: `const Destructor transient = -1 as Destructor;` with `type
  Destructor = extern function<void(copy ptr<uint8>)>;`, `const Handle invalid = -1 as
  Handle;`. That is what C has in `SQLITE_TRANSIENT` (`((sqlite3_destructor_type)-1)`)
  and `INVALID_HANDLE_VALUE`: a number that C compares or passes on, which leads to no
  code and no memory that the program found. Making one needs no `unsafe`, as a whole
  number `as ptr<T>` needs none anywhere; following it, or calling it, does. The number
  is an address of 64 bits: from the smallest `int64` up to the largest `uint64`, where
  `-1` and `0xFFFFFFFFFFFFFFFF` are the same address. The type after `as` is the type
  of the constant, so `const ptr<int> p = -1 as ptr<uint8>;` is an error. Such a
  constant is not a number: nothing is worked out with it in another constant, and it
  is not the length of an array or a number argument. It is compared with `==` and
  `!=`, and as a pattern of `switch by` it matches that address.
- A constant is a value, not a place: it is used without a passing mode and cannot be
  assigned to. A parameter or a variable may have its name, and hides it where it can
  be seen (see "Variables and mutability"). There the name is the variable, so it is
  no constant: `int[size]` in a function with a parameter `size` is an error, and so
  is `size` as the number of `[value; size]` or as a generic argument. A constant
  this file may not use (`private` to another file, or not `public` in another
  package), or one in a module this file does not import, is not seen at all.
- The length of an array type may be a constant: `int[cells]`.
- `[value; count]` is an array with `count` places that all hold `value`:
  `int[cells] grid = [0; cells];`. The count is a whole number, a constant, or
  arithmetic on those. The value is copied into every place, so its type must be one
  that can be copied.
- A generic parameter can be a number: `type Lanes<T, const int count> { ... }` is used
  as `Lanes<float32, 4>`. The argument is a whole number that is not negative, a
  constant (`Lanes<float32, width>`, `Lanes<float32, geo::size>`), or a number parameter
  of the code around it: `Lanes<T, count> again<T, const int count>(ref Lanes<T, count> l)`.
  A call works the number out from its arguments, as it does a type. `Lanes<int, 4>`
  and `Lanes<int, 8>` are different types. A type is given where the declaration asks
  for a type, and a number where it asks for a number; anything else is an error that
  says which argument is wrong.
- In the code it belongs to (a generic function, the methods of an `extend<T, const int
  lanes>` block, and closures in them), a number parameter is also a value: an `int`
  that is a constant, like a module-level `const`. It works in arithmetic, comparisons
  and conditions, as a range (`for (int i in 0..lanes)`), as an argument, in `format`,
  as the count of `[value; lanes]`, and as the length of an array type, `T[lanes]`.
  `[value; lanes] as Vector<T, lanes>` makes a vector of those lanes, and `size_of::<
  Vector<T, lanes>>()` is known. Each instance has its own number written into the
  code, so a loop over `0..lanes` runs a known number of times. The parameter is not a
  place: it cannot be given another value or passed with `borrow` or `move`, no
  variable or parameter of that code takes its name, and the name is unknown outside
  that code.
- `type Name = Type;` gives a type another name. The alias and the type are the same
  type everywhere: `Grid` is `int[32]`. An alias may have generic parameters, and
  `Alias::Variant` and `new Alias(...)` work where the alias names an enum or a type.
- Both can be `private` or `public`, and are imported like any other name.
- In a `switch by` pattern, a lone name that is a constant this file can see stands
  for the constant's value: the arm matches when the value equals it, as if the value
  were written there (`limit => ...`, `Shape::Circle limit => ...`, `some limit => ...`).
  This holds for constants of every kind: numbers, `str`, `char` and `bool`. Any other
  lone name, also one of a constant that this file cannot see, is a new name for the
  value. Where a parameter, a variable or a number parameter of the constant's name
  hides it, the name could be either, and a lone name of it in a pattern is an error.

## Compile-time functions

```
compile uint32[256] crc_table() {
    mut uint32[256] table = [0; 256];
    for (int i in 0..256) {
        mut uint32 c = i as uint32;
        for (int k in 0..8) {
            c = if (c & 1) == 1 { 0xEDB88320 ^ (c >> 1); } else { c >> 1; };
        }
        table[i] = copy c;
    }
    return table;
}

const uint32[256] crc = crc_table();      // run while the program is compiled
const int fib20 = fib(20);
const str banner = shout("ready");        // a `String` it gives becomes the text
```

- `compile` in front of a function or a method, after `public` or `private`, makes
  it one the compiler can run while it compiles. It is also an ordinary function: a
  call while the program runs is a call like any other. Only a function or a method
  is `compile`, and it is not `unsafe`, a `routine` or `extern "C"`.
- The compiler runs it where a constant is needed: the value of a `const` may call
  `compile` functions and methods (`const int n = fib(20) + 1;`), and `compile` code
  may call other `compile` functions and use other constants. A call of a function
  that is not `compile` in the value of a constant is an error ("the value of the
  constant `a` is worked out when the program is compiled, but `plain` is not a
  `compile` function"). A constant whose value is an array, a tuple or a value of a
  `type` or an `enum` (`const Pair<int> p = new Pair<int>(5, 6);`, `const uint8[4]
  bytes = [1, 2, 3, 4];`) is worked out the same way, with nothing to call.
- `compile` code is safe hkl: numbers, `bool`, `char`, `str`, `String`, `List`,
  `Map`, types, enums, tuples, arrays, `T?`, `T!E`, loops, recursion, generic
  functions, function values and closures, interfaces and values of them, methods,
  `format`, and the functions of the standard library that are made of these. It may not do what would make the same source build
  differently, or reach outside the compiler: `unsafe`, calls of C, `ptr`, `invoke`
  and `wait`, module-level variables (they get their values when the program starts),
  and the standard library's files, network, clock, environment, programs, locks and
  output (`std::io`, `std::fs`, `std::net`, `std::process`, `std::env`, `std::time`,
  `std::sync`, `std::library`, `std::test`, and `system_seed` of `std::random`; a
  `Random` with a seed of its own gives the same numbers every time). Of these
  modules, the functions that are `compile` themselves, the calendar of `std::time`,
  may be called.
  This is checked where the function is declared, also through the functions of the
  program it calls: "`prints` is a `compile` function and may not reach outside the
  compiler (files, the network, the clock, the environment, programs, output):
  `println` of `std::io` does", "... and may not use `unsafe`: it calls `helper`, where
  ...". A closure is part of the code it is written in, and a function that the code
  uses as a value counts like one it calls, as whoever gets the value may call it:
  "... it passes on `helper`, where ...". What is reached only through a value of an
  interface is stopped when it runs: "working out the constant `heard` at compile
  time, `noise` cannot run: it calls `println`, which reaches outside the compiler".
- Function values run as they do in the program: a function by its name, a closure
  that captures with `copy`, `ref` or `borrow`, and one made with `heap`, which owns
  what it captures. The value of a constant may have them too: `const int n =
  apply(double, 21);`, where `double` must be `compile` like a function that is
  called, and `const int n = apply(function int(copy int x) { return x * x; }, 12);`,
  where the closure is `compile` code. In messages a closure is named by the function
  that makes it: "a closure in `sorted` stopped: division by zero".
- A method called on a value of an interface (`ref Shape`, `heap<Shape>`) is that of
  the type behind the value, and a `switch by` over one asks for that type, as in the
  program.
- The pure functions of the standard library are `compile`, so the value of a
  constant may call them: `const int? port = parse_int("8080");`, `const uint32 size
  = next_power_of_two(1000 as uint32);`, `const int days = days_from_date(2024, 3,
  1);`. These are:
  - `std::text`: the bytes (`is_digit`, `is_letter`, `is_space`), numbers as text and
    back (`int_to_text`, `parse_int`, `parse_int_base`, `int_to_text_base`,
    `uint_to_text_base`), looking into text (`starts_with`, `ends_with`, `find`,
    `find_last`, `occurrences`, `contains`, `equal_ignoring_case`), `trim` and its
    two ends, `split`, `split_on`, `lines`, `words`, building text (`concat`, `join`,
    `replace_all`, `replace_first`, `repeat`, `pad_left`, `pad_right`, `to_upper`,
    `to_lower`, `to_string` of a `str`), and the characters (`chars`, `char_count`,
    `to_utf16`, `from_utf16`, `from_utf16_lossy`);
  - `std::math`: `min`, `max`, `clamp`, `abs`, `sign`, `pow_whole`, `gcd`, `lcm`,
    `modulo`, the `checked_` and `saturating_` arithmetic, `to_radians`,
    `to_degrees`, `lerp`, `smoothstep`, `is_nan` and `is_finite`; the functions that
    the C library works out (`sqrt`, `sin`, `floor` and the others) are not;
  - `std::bits`: every function on the bits of a number but the byte orders of the
    machine (`is_little_endian`, `to_big_endian` and the others), the methods of
    `Field`, and those of `BitSet`;
  - `std::time`: the calendar (`is_leap_year`, `days_in_month`, `days_from_date`,
    `date_from_days`, `weekday_of_days`), the methods of `Duration` and its `+`, `-`
    and `<`, and the methods of `DateTime` that read no clock (all but `now_utc` and
    `now_local`);
  - `std::sort`: every function: `sort`, `stable_sort`, also `_by` a function,
    `_by_key` and `_with` an order, `select_nth`, `reverse`, `is_sorted`,
    `lower_bound`, `upper_bound` and `binary_search`, and `new` of the orders. While
    the compiler runs them, `sort` too keeps equal elements in the order they had;
  - `std::random`: the methods of `Random` that a seed decides (`new`, `next`,
    `next_int`, `next_index`, the floats, `next_bool`, `chance`, `fill`, `split`),
    and `pick` and `shuffle`;
  - `std::container`: `each`, `copied`, `smallest`, `largest` and `total`; `sort`,
    `stable_sort` and `each` of a `List`; `each`, `keys` and `values` of a `Map`;
  - and the built-in methods of `T?` and `T!E` (`is_some`, `is_none`, `or`, `is_ok`,
    `is_error`, `ok`, `error`), `len` and `is_empty` of a `str`, and `wrapping_add`,
    `wrapping_sub` and `wrapping_mul`.
  `compile` code itself may call every function of the standard library that is made
  of what `compile` code may use, `compile` or not, and the methods of `String`,
  `List` and `Map`, which the compiler runs itself; the value of a constant calls only
  functions and methods that are `compile`.
- The compiler runs the code after the program is checked, on the checked program
  with its types. A `panic`, an index out of range, a whole number that leaves its
  type, a division by zero and everything else that stops a program stops the run
  and is an error at the place it happened: "working out the constant `wrong` at
  compile time, `checked` stopped: n is too large". Making a value of a type of the
  program with a `drop` of its own is such an error too, as the compiler does not
  release values while it runs code.
- A run has limits, so that the compiler cannot hang or run out of memory:
  10,000,000 steps (an expression or a statement is one), 256 MB of values, 10,000
  calls in each other, and 40,000 calls and expressions in each other. What closures
  do and capture counts like everything else. Going past one
  is an error at the constant: "working out the constant `forever` at compile time,
  `spin` ran for more than 10000000 steps".
- What a run gives is written into the program as if it were written there: a
  number, a `bool`, a `char` or a `str` (a `String` the function gives, for a `const
  str`) stays a constant and is put in where it is used, also as the length of an
  array, a number argument or a pattern; an array, a tuple, a `T?` or a value of a
  `type` or an `enum` made of those is a module-level variable without `mut` that the
  program has once. A constant of a type that holds memory the compiler made
  (`String`, `List`, `Map`, `heap`, a slice) is an error before anything runs: "a
  `List<int>` holds memory that is gone when the compiler is done". As the value is
  written there, a value of a type with a field that the constant's file may not use
  (a `Duration` of `std::time`, a `Random`) is an error at that field; what such a
  value gives is a constant (`const int frame = Duration::milliseconds(16)
  .whole_microseconds();`).
- A function that needs such a constant where only a constant goes (the length of an
  array, `[value; count]`, a number argument, a pattern) cannot itself run before the
  constant is worked out; calling it from `compile` code for that constant is an
  error that names the constant. A constant that needs its own value is an error.
- The values that runs give are part of what the cache of checked units keys on (see
  "The compiler"), so a change in a `compile` function, or in anything it calls,
  checks the program again where it matters. The same source always gives the same
  values.

## Text with values in it

```
import std::io;
import std::string;

String line = format "total: {total}, average: {total / count}";
println(ref format "{name} has {(ref items).len()} items");
println(ref format "{name:<10}|{score:>6}|{share:8.2}|{flags:#06x}");
println(ref format "{balance:+} {id:05} {mask:b} {title:*^20}");
```

- `format "..."` makes a new `String`. What stands between `{` and `}` is an expression;
  its value is written into the text. `{{` and `}}` are braces. The word `format` is
  what says that a `String` is made here: nothing is allocated without it.
- A value can be written if its type implements `Show` from `std::string`:
  `void show(ref self, borrow String out)`. The numbers, `bool`, `char`, `str` and
  `String` do. A type of your own implements it to be usable between the braces.
- What is built in can be written too, if its parts can: an array or a slice as
  `[1, 2, 3]`, a tuple of up to four parts as `(1, true)`, a `T?` as its value or
  `none`, a `T!E` as its value or `error` and the error (`error NotFound`), a
  `heap<T>` as the `T` it holds, and a built-in `Error` by its name. `List` and
  `Deque` are written like arrays, a `Map` as `{ann: 30, bo: 25}` and a `Set` as
  `{7, 2}`, in the order things were added. A text inside any of these is written as
  it is, without quotes. A `void!` has no value to write and cannot be shown.
- The values are read, not taken: a variable used between the braces needs no mode and
  is still there afterwards.
- A reference to a `String` can be passed where a `ref str` is wanted, so
  `println(ref name)` and `println(ref format "...")` work without `as_str()`.
- After the value, a `:` and a form say how it is written: `{total:8}`. The `:` is a
  single one that stands outside parentheses, brackets, braces and texts, so a value
  may still hold `::`, a `switch by` or a text with a `:` in it.
- A form is made of these, each only if wanted, in this order:
  - where the value goes in its width: `<` left, `>` right, `^` in the middle. A
    character in front of it fills the width instead of spaces: `{title:*^20}`. It
    cannot be `{`, `}` or `"`. Without one, numbers go to the right and everything
    else to the left;
  - `+`: a number that is not negative gets a `+`;
  - `#`: a whole number in another base gets `0x`, `0b` or `0o` in front;
  - `0`: zeros between the sign and the digits, up to the width: `{id:05}` is `00042`;
  - the width: the least number of characters. A value that is wider is written whole;
  - `.` and a precision: how many digits follow the point: `{share:.2}`;
  - the base of a whole number: `x` and `X` (16, small or capital letters), `b` (2),
    `o` (8). A negative number is written with a `-` and its size: `{-255:x}` is `-ff`.
- A width and where the value goes work for every value that can be shown, also a
  type of your own, without doing anything for it. A base is for whole numbers, a
  precision for numbers with a fraction, `+` and `0` for numbers; for anything else
  they are errors when the program is compiled: "a precision (as `.2` after the `:`
  in a `format` text) is for numbers with a fraction, not for a `int`".
- A form that is not one is an error that says what a form is made of.
- Nothing more is allocated for a form: the value is written into the text that is
  being built and brought to its width there.
- For a type of your own: `Show` has a second method, `show_as(ref self, borrow
  String out, ref Form form)`, which `format` calls for a value with a form. It is
  written in the interface: it shows the value and then calls `(borrow out).pad(start,
  ref form, false)`, which brings what was written from `start` on to the width. A
  type that has more to say about its form writes `show_as` itself; `Form`
  (`std::string`) has the fields `width`, `fill`, `align`, `sign`, `prefix`, `zeros`,
  `precision` and `base`.
- What a program prints is collected in a buffer of the runtime and sent out when the
  buffer is full, when the program ends, before anything goes to the error output and
  before input is read. Output and error output therefore keep their order.

## Text

```
import std::string;
import std::text;

mut String name = new String("hello world");
str first = name[0..5];                     // a view of a part, as on a `str`
bool same = name == "hello world";          // a `String` compared with a text
(borrow name).insert(5, ",");
for (char c in chars(ref name)) { ... }

int? flags = parse_int_base("ff", 16);
float? ratio = parse_float("1.5e-3");
List<str> rows = lines(ref content);
String shown = pad_left(ref int_to_text_base(255, 2), 12, '0');
```

A `str` is a view of text and a `String` owns it. Both are bytes that are written as
UTF-8, and every position and length counts bytes.

- A string literal is a `str`. It does not become a `String` by itself, because that would
  allocate invisibly: write `new String("text")`.

- A `String` is indexed like a `str`: `name[i]` is one byte, `name[a..b]` a `str` that
  views a part. The view keeps the `String` borrowed: it cannot be changed while the
  view is in use. This works for every type that has a `str as_str(ref self)` and no
  `at` of its own.
- `==` and `!=` compare a `String` with a `str`, in either order, as the text it
  holds. Two `String`s compare the texts they hold.
- `insert(at, text)` puts text in at a byte, `remove(from, to)` takes the bytes of a
  range out, `truncate(length)` keeps the start, and `pop()` takes the last character
  off as a `char?`. `String::with_capacity(bytes)` and `reserve(more)` make room
  beforehand.
- `as_bytes()` on a `str` or a `String` is its bytes as a `uint8[]`.
  `String::from_bytes(ref bytes)` makes a text of bytes and fails with
  `Error::InvalidData` if they are not UTF-8; `String::from_bytes_lossy` puts the
  character U+FFFD in the place of every byte that is not. `is_utf8(ref bytes)` asks.
  `push_bytes(ref bytes)` adds bytes to a `String` as they are, as `push_byte` adds
  one, for bytes that are known to be UTF-8 already: nothing checks them, and what
  reads characters shows a byte that is not UTF-8 as U+FFFD.
- `chars(ref text)` hands out the characters of a text one by one, for a `for` loop,
  without allocating; `char_count` counts them. `to_utf16` gives the text as the
  16-bit numbers that the functions of Windows take, and `from_utf16` reads such
  numbers, failing with `Error::InvalidData` where half of a pair stands alone;
  `from_utf16_lossy` puts the character U+FFFD in the place of such a half.
- `parse_int` and `parse_float` read a number and give `none` for anything that is not
  one as a whole: no spaces, no `+`, no `0x`. A float is digits with an optional `-`,
  fraction and power of ten (`-1.5`, `2`, `6.02e23`), or `inf`, `-inf`, `nan`.
  `parse_int_base(text, base)` and `int_to_text_base(value, base)` work in a base
  from 2 to 36 with letters for the digits above 9 (read in either case, written in
  lower case); `uint_to_text_base` writes all 64 bits of a number without a sign.
- `find_last` is `find` from the end. `occurrences(text, part)` counts how often a part
  is there, each one starting behind the one before. `equal_ignoring_case` compares
  without the case of the ASCII letters.
- `trim_start` and `trim_end` take the spaces, tabs and line breaks off one end.
  `split_on(text, separator)` splits on a text where `split` splits on one byte.
  `lines(text)` gives the lines without their line breaks, which are `\n` or `\r\n`; a
  line break at the very end starts no further line. `words(text)` gives the parts
  between spaces, tabs and line breaks, however many stand together, and no empty
  ones. All of these give views.
- `replace_all(text, part, instead)` and `replace_first` give a new `String`; so do
  `repeat(text, times)`, and `pad_left(text, width, fill)` and `pad_right`, which
  count characters.

## Files in the program

```
const str help = embed "help.txt";
print(embed "banner.txt");
```

- `embed "name"` is the content of a file as a text, read when the program is
  compiled. The program then carries the content with it and needs the file no more.
- The name is looked for beside the file that `embed` is written in. It is written
  out as a text; it cannot be worked out.
- The content is a `str` like any text literal. A file that cannot be read is an
  error where the `embed` is.

## Operators on your own types

```
extend Vec2 with Add {
    Vec2 add(ref self, ref Vec2 other) {
        return new Vec2(self.x + other.x, self.y + other.y);
    }
}

Vec2 c = a + b;
c += a;
```

- `+`, `-`, `*`, `/` and `%` on a type of your own call the method of a built-in
  interface: `Add.add`, `Sub.sub`, `Mul.mul`, `Div.div`, `Rem.rem`, each declared as
  `Self name(ref self, ref Self other)`. Unary `-` calls `Neg.negate(ref self)`.
- Both sides have the same type and the result has it too. Both sides are read, not
  taken: `a + b` leaves `a` and `b` as they were.
- `a += b` is `a = a + b`, with `b` worked out before `a` is found; the old value of `a`
  is released.
- The numbers implement these interfaces, so generic code can ask for them:
  `T sum<T: Add>(ref T a, ref T b) { return a + b; }` works for `int` and for `Vec2`.
- `==` and `<` have their own interfaces, `Equal` and `Ordered`, described further down.
- `==` and `!=` work on any two values of the same type. Two `heap<T>` are equal when
  what they hold is.

## Allocation

The compiler never chooses the heap silently.

| Form | Meaning |
|---|---|
| unannotated | Inline or on the stack |
| `stack` | Guaranteed stack; compile error if impossible |
| `heap` | Guaranteed heap; the value is an owning `heap<T>` |

A recursive type without `heap` is a compile error that says to add it: a `type` or
`enum` may not contain itself except behind `heap<T>`, `ptr<T>` or a list.

## Passing modes

Every parameter declares exactly one mode; a parameter without one is a compile
error. At a call site the mode is required when passing a named variable, and
omitted for literals and temporaries.

| Mode | Meaning | Restriction |
|---|---|---|
| `copy` | Shallow copy; caller keeps the original | Only types that own no resource |
| `deep` | Deep copy | Type must implement `Deepcopy`, or be a `T?`, `T!E`, tuple, array or `heap<T>` of such types |
| `ref` | Shared read-only reference | |
| `borrow` | Exclusive mutable reference | Variable must be `mut` |
| `move` | Ownership transfers; caller cannot use it afterwards | |

A type is copyable when all its fields are copyable and it has no destructor.
The compiler determines this itself; there is no annotation.

A parameter that the function owns (`move`, `copy` or `deep`) can be declared `mut`
after its mode: `int total(move mut List<int> numbers)`. The function may then change
it and borrow it for changing, as a `mut` variable; the caller sees nothing of that.
A `borrow` parameter can be changed as it is, and nothing is changed through a `ref`.

```
float32 scale(ref Vec2 v, copy float32 factor) { ... }

scale(ref a, 2.0);
(borrow buf).fill();
consume(move buf);
```

- A mode is required on every variable or part of one that is handed to a call: `take(ref a)`,
  `take(ref c.n)`, `take(copy items[0])`, `Shape::Circle(move r)`, `(ref v).len()`.
  Reading a field or an element (`c.n`, `items[i]`) is not a call and needs none.
- Storing a variable needs a mode as well: `Memory b = move a;`, `b = copy a;`,
  `Memory { size = copy size; }`. Arithmetic such as `c += a` or `a + 1` only reads and needs none.
- `return a;` needs no mode. The function signature says how the result is handed back:
  `ref float32 f(...)`, `copy int get(ref self)`. Without a mode the result is moved out.
- A parameter accepts only its own mode, except that a `move` parameter also accepts
  `copy` and `deep`, which hand over a copy and keep the caller's value.
- A number written out and passed by `ref` (`ref 0.25`) is put in a temporary of the
  type that the parameter refers to: a `float32` for `ref float32`, and for `ref T`
  where `T` is a `float32`.
- Nothing can be changed through a `ref`; a method with `borrow self` needs a `borrow` receiver.
- A `borrow` parameter changes what it is given, so it takes a place that the caller
  keeps: a variable, a part of one or an element (`borrow w`, `borrow p.x`,
  `borrow items[i]`), what a `heap` value, a pointer or a `borrow` leads to, or what a
  call gives by `borrow`. A value made right there is no such place: arithmetic
  (`setb(w + 0.0)`), a number, `none`, a cast, what a call gives by value, the value
  of an `if` or a block, an array written out. Passing one, with `borrow` in front or
  without a mode, is an error, because the change would be lost: "this is no
  variable: a `borrow` parameter changes what it is given, so it takes a variable, a
  part of one or an element; this would change a value nobody keeps". The same holds
  for a receiver: `new List<int>().push(1)` and `(borrow make()).push(1)` are errors,
  and inside a `mode borrow` block, where `setb(w + 0.0)` borrows `w` but still makes
  the sum right there. A slice made right there (`(borrow list).as_mut_slice()`) and a
  value with a `borrow` in it (a cursor made with `borrow list`) are fine: what is
  changed through them is the caller's. A `ref` parameter only reads, so it takes a
  value made right there (`look(make())`).
- `copy` is rejected for a type that implements `Drop` or contains `String`, `List`, `Error`,
  a `heap<T>` or a `borrow`. `deep` needs `Deepcopy`.

## Mode blocks

A `mode` block gives variables a default mode for a whole block.

```
mode borrow {            // every variable written without a mode is borrowed
    a = b + c;           // (borrow a) = (borrow b) + (borrow c)
}

mode borrow (a) {        // only the listed variables
    mode copy (b, c) {
        a = b + c + move d;   // (borrow a) = (copy b) + (copy c) + (move d)
    }
}
```

- Without a list the block covers every variable; with a list, only those named.
- Blocks nest. The innermost block that covers a variable decides its mode.
- An explicit mode always wins over the block.
- The block mode applies to every mention of a covered variable, including the target of
  an assignment. `mode copy { a = b + c; }` therefore assigns to a copy of `a` that dies
  with the statement, and has no effect on `a`. The compiler warns about this, and about
  `(copy a) = ...` and `(deep a) = ...` in general.

## Lifetimes

```
type Holder<a> {
    str name;
}

extend<a> Holder<a> {
    void rename(borrow self, ref<a> str name) { self.name = copy name; }
    str name(ref self) { return self.name; }
}

ref<a> str longest<a>(ref<a> str x, ref<a> str y) {
    return if (ref x).len() > (ref y).len() { x; } else { y; };
}

void split_words<a>(ref<a> str text, borrow<a> List<str> words) { ... }

extend Picker {
    ref<a> str pick<a>(ref self, ref<a> str other) { return other; }
}
```

- A function keeps nothing it is given, unless its declaration says so. It may not
  store what a parameter refers to in what another parameter refers to (`self`
  included), nor in a module-level variable: "`self` would keep a reference to `name`,
  but a function keeps nothing it is given unless its declaration says so: give both
  the same lifetime, like `<a>` after the name of the function and `ref<a>` or
  `borrow<a>` on both".
- A lifetime is a lowercase name declared with the generic parameters: `longest<a>`,
  `extend<a> Holder<a>`, `type Holder<a>`. It is written after `ref` or `borrow`
  (`ref<a> str`), or as an argument of a type that declares one (`Holder<a>`), and
  only where a function is declared (see "Where a lifetime is written" below).
- Parameters that name the same lifetime are joined: what one refers to may be stored
  in the other, if that one is a `borrow`. Nothing is stored through a `ref`: a
  `Cell`, which is changed through one, holds only what refers to nothing (see
  "Values with several owners").
- A generic parameter is a name too: `List<T>::push(borrow self, move T value)` keeps
  `value`, since both name `T`. In an interface, `self` names the parameters of the
  interface.
- A `ref` or `borrow` parameter is a reference to a place of the caller, and the value
  in that place may refer to more. A name in the type (`ref List<T> items`) joins only
  what the value refers to; a lifetime after the mode (`ref<a> String text`) joins the
  place as well: `borrow<a> List<str> words` names the list and the texts in it. A
  value taken out of the place, by `copy` (`copy items[0]`) or by `move` (which only a
  value that can be copied allows), refers to what that value refers to, not to the
  place.
- At a call, the arguments keep what the declaration says and nothing else:
  `(borrow names).push(copy view)` keeps what `view` refers to borrowed while `names`
  is in use; `(borrow commands).begin(ref pass, ref [background])` keeps nothing.
- A method of an `extend ... with` block keeps and hands back what the method of the
  interface says, whatever its own declaration says: calls through the interface
  trust that. A `next` of `Iterator<T>` hands out what the iterator refers to, so it
  cannot hand out a view of a list the iterator owns.
- A call of a function value keeps nothing of its arguments. A function whose
  lifetimes let it keep something cannot be used as a value: "`put` may keep what it
  is given, as its lifetimes say, so it cannot be used as a value".
- A type's lifetimes are names for joining parameters, nothing more: a value with
  references keeps all it refers to borrowed while it is in use, whatever lifetimes its
  type has.

What a result refers to:

- A result whose type names a lifetime (`ref<a> str`, `Holder<a>`) refers to the
  parameters that name it; with the lifetime after `ref`, to their places too.
- A result whose type names a generic parameter (`T?`, `List<U>`) refers to what every
  parameter that names a generic parameter refers to: a value of one generic parameter
  may have been made of a value of another by the functions of their interfaces.
- A result that is a reference or view and names nothing (`str`, `ref Item`, a type
  with a reference field and no lifetime written) refers to `self` and to what is
  handed over by `copy` or `move`, if there is a `self` that refers to anything;
  without one, to every parameter that refers to anything.
- A function may return only references that come from what its result refers to:
  "this returns a reference to `other`, but the result of a method refers to `self`
  only: give `other` and the result the same lifetime, like `<a>` after `pick`, and
  `ref<a>` on the result and on `other`".

Where a lifetime is written:

```
void look<a>(ref<a> Holder holder) {}      // `a` names the place and all inside it
void read<a>(ref Holder<a> holder) {}      // `a` names what is inside only
void both<a>(ref<a> Holder<a> holder) {}   // error: `a` after the mode says it all
type Pair<a> { ref<a> String left; }       // error: no lifetime on a field
ref<a> str kept = ref text;                // error: no lifetime in the type of a variable
```

- A lifetime after `ref` or `borrow` names the place the parameter points at and all
  that the value there refers to. A lifetime in the type (`Holder<a>`) names only what
  the value refers to. Writing the same name in both places is an error: "`a` after
  the mode names all that `holder` refers to already: leave it out of the type".
- A field has the lifetimes of the type it is in. A lifetime is not written on a
  field, but where the type is used: "a field has the lifetimes of the type it is in:
  leave `a` out here, and name it where `Holder` is used, like `Holder<a>`".
- A lifetime is written only where a function is declared. In the type of a variable
  or of a closure it is an error, since it would say nothing: "a lifetime is written
  only where a function is declared, not in the type of a variable: leave `a` out, the
  checker follows what it refers to".
- A lifetime argument may be left out: `Parser` for `type Parser<a>`. Outside the
  declaration of a function it is always left out.

## Borrow checking

The borrow checker runs after the type checker, one function at a time, and only rejects
programs. These are its rules.

Values:

- A variable that is used before it has a value on every path that leads to the use
  (`int x;` followed by a read) is zero from its declaration on, with an info (see
  "Zero"). If its type has no zero, that is an error: "`h` is used here, but it may
  not have a value yet: `heap<int>` always points at a value, so it has no zero".
- A variable cannot be used after it was moved away (`take(move a); look(ref a);`).
  Giving it a new value makes it usable again.
- A move on one path counts: after `if flag { take(move a); }`, `a` may have been moved.
  A path that leaves the function does not count.
- A move inside a loop is missed in the next round, so it is an error unless the
  variable gets a new value in the same round or the loop is left right after.
- An explicit `move` always moves, also for a plain number.
- A variable used as the value of a block, of a `switch by` arm, or of a `return` is
  handed on: it is moved, unless its value can simply be copied. After
  `Res picked = if flag { a; } else { b; };` neither `a` nor `b` may be used. This only
  applies where the value is used; a statement like `if flag { a; }` takes nothing.
- Only a whole variable can be moved. A part of one (`move p.first`, `move *boxed`), a
  loop variable and a name in a `switch by` arm that is a view cannot, unless the value
  can be copied. Use `deep`, `ref`, `replace`, or switch over `move` of the value.

Borrows:

- While a `borrow` of a variable is alive, the variable cannot be used in any other way.
- While a `ref` of a variable is alive, the variable cannot be changed, moved, or borrowed
  for changing. Any number of `ref`s may be alive together.
```
type Buffer { ref Device device; int handle; }
extend Buffer with Drop {
    void drop(borrow self) { println(ref format "buffer of device {self.device.handle} goes"); }
}

Device device = new Device(7);
Buffer buffer = make_buffer(ref device, 1);
take(move device);      // error: `device` cannot be moved: `buffer` still refers to it
```

- A borrow is alive as long as something that holds it is still going to be used: it ends
  at the last use of the reference, not at the end of the block. Inside a loop it lasts
  to the end of the loop.
- A value whose `drop` may read what it refers to uses its references until it is
  released, at the end of its block, even after its last use. Until then, what it
  refers to cannot be moved, changed or released. This holds for a type that
  implements `Drop` and holds a reference, and for every value that holds one of them:
  a field, an element of a list or an array, a `T?`, a `heap` closure that took one
  over with `move`. A `List<str>` frees its memory but never reads the texts, so its
  borrows end at its last use, like those of any other value.
- A value that is moved away, or handed back, is not released where it was: its
  references go with it.
- Variables are released in the reverse order of their declarations, at the end of
  their block and before `return`, `break`, `continue` and `?`. A variable must not be
  released while one that is released after it still refers to it with such a `drop`:
  "`device` is released here before `buffers`, whose `drop` may still use it: what is
  declared later is released first, so declare `device` before `buffers`".
- Inside one call, the borrows of all arguments start together, after the arguments have
  been computed. `(borrow xs).push((ref xs).len())` is fine; `both(borrow a, ref a)` is not.
- What an operand has worked out stays as it is until it is used (see "The order
  things are worked out in"). An argument may not move a variable that an argument
  before it hands over by reference (`show(ref name, take(move name))`), nor change
  what an argument before it refers to (`total((ref xs).as_slice(), grow(borrow
  xs))`). A place that lies in something that moves when it is changed (an element
  of a container, what is behind `heap`, what a call gives) keeps that from being
  changed as well: `(borrow lists[0]).push(grow(borrow lists))` is an error,
  `(borrow list).push(grow(borrow list))` is not. The same holds for the left side of
  an operator of a type of its own while the right side is worked out, for what is
  indexed while the index is, for a closure that a `heap` value holds while the
  arguments of its call are, and for the value of an assignment while the place is:
  `views[clear(borrow texts)] = (ref texts[0]).as_str()` is an error,
  `xs[0] = grow(borrow xs)` is not.
- A `for` loop keeps its collection borrowed for the whole loop, and the names in a
  `switch by` arm keep the value being switched over borrowed while they are in use.
- Views count as references: a `str`, a slice, and any type with a reference field. The
  `str` from `(ref s).as_str()` keeps `s` borrowed, so `s` cannot be changed while the
  view is in use. A generic type is a view through its arguments only if it holds a
  value of them: `List<str>` is a view, `extern function<...>` is not, since it is the
  address of some code and refers to nothing. Numbers, enums without references and
  handles refer to nothing either.

How long references live:

- A function may only return a reference or view that comes from what the caller handed
  in: a `ref` or `borrow` parameter, `self`, or a view passed by value. Returning a
  reference to a local variable or to a by-value parameter is an error.
```
str part = first_part(make_text());             // `first_part(ref String text)`: refers to the temporary
Holder held = new Holder(copy step, fresh());   // `fresh()` belongs to `held`
```

- What a call gives back refers to the arguments its declaration says (see
  "Lifetimes"): `(ref table).get(ref key)` refers to the values of `table`, not to
  `key`, and does not keep `table` borrowed when `get` hands out a copy of a value. A
  value made right there and given without a mode where the call takes `ref`
  (`look(make())`, `make().as_str()`, a `ref` field in `new`) is a temporary that the
  result may refer to. A value given by `copy` or `move` belongs to the
  callee, or to what `new` makes: nothing refers to it. `new`, tuples and arrays refer
  to all their values; a call of a function value to what all its arguments refer to
  (and to the places they hand over, if its result is a view that no generic parameter
  names), and to what it captured.
- A closure that captures refers to what it captures; a plain function and an
  `extern function` refer to nothing.
- A reference cannot be stored in something that lives longer than the value it points
  at: `(borrow names).push((ref s).as_str())` is an error when `s` dies before `names`.
- Storing through a `borrow` variable stores in what it points at:
  `borrow List<str> into = borrow names; (borrow into).push(view);` keeps `view` in
  `names`.
- A module-level variable cannot keep a reference to anything: it lives as long as the
  program.
- What a function owns, a parameter passed by `copy` or `move` and what a closure made
  in it captures, is gone when the function returns: nothing the caller lent may keep
  a reference to it.
- A reference to an element of a slice, or to what a `ref` field points at, refers to
  where the slice or the field points, not to the variable that holds it. That holds
  for the `ref` field itself too: `ref self.owner` of a field `ref Owner owner` refers
  to the owner, so a method of a view can hand it on in a result that names the
  lifetime of what `self` refers to (`Child<a> child(ref self)` of a `View<a>`).
- A `ref` or `borrow` field refers to the place it is given. In `new` and in a value
  built field by field it is given with `ref` or `borrow`, or as a value made right
  there; a value taken out of a place with `copy`, `move` or `deep` is no place: "the
  field `owner` is declared `ref`: it refers to the place it is given, so give it with
  `ref`, not `copy`".
- A reference to a part of what a call gives refers to what the call refers to:
  `ref (ref table).get(ref key).name` and `ref (*box_of(ref holder)).name` keep
  `table` and `holder` from being changed while they are in use.
- `deep` copies what a value owns, not what it refers to: `deep` of a `List<str>`
  refers to the same texts.

```
type Cursor { ref String target; }

cursor.target = new String("x");      // error: `target` is a `ref` field
(ref h).get().count = 5;              // error: what `get` gives is a `ref`
(borrow (ref h).get().numbers).push(5);   // error
borrow String text_of(ref self) { return self.text; }   // error: `self` is a `ref`
(borrow h).get_mut().count = 5;       // fine: `get_mut` gives a `borrow`
```

- A reference cannot be pointed somewhere else. Assigning to a `borrow` variable, or
  to a `borrow` field, writes through it.
- Nothing is changed through a `ref`, wherever it is in a place: a `ref` variable, a
  `ref` field, what a call gives by `ref`, or `(ref x)`, also behind `*` of a `heap`
  value (`(*boxed).name` of a `ref heap<T> boxed`). This holds for assigning,
  for `+=` and the like, for `borrow` of the place, for a receiver or an argument
  that is taken by `borrow`, and for a `borrow` result or variable made from the
  place.
- A place may start from what a call gives by `borrow`, or be all of it:
  `(borrow counts).get_or_insert(copy word, 0) += 1;`. The call is made after the
  value is worked out, so the value may use and change what the call points into:
  `... += fill(borrow counts)` is fine. What is stored there is kept by what the
  call points into. The result of an `invoke` does not go there: it is written when
  the task is done, and that place may be gone by then.
- A part of what a call gives by value is no place: assigning to it is an error,
  since the value is gone at the end of the statement. A slice that a call gives
  (`as_mut_slice()[0] = 1`) is a view, and its elements are places.
- A function declared `ref T f(...)` cannot return a temporary: `return new Res(1);`.
- Nothing may refer to a temporary after its statement. Storing a view of one in
  something that lives on (`(borrow names).push((ref text()).as_str())`), assigning it to
  an existing variable, returning it, or using it as the value of a block is an error.
  Declaring a new variable is fine, because that keeps the temporary for the block.

```
String? kept(ref String? name, ref String text) {
    String n = name?;                        // error: `?` would take the value out
    String m = (move name).or(new String("x"));   // error: `or` takes it
    heap<String> b = heap move text;         // error
    return none;
}
```

- A value that owns a resource cannot be taken out through a reference, on any path
  that takes a value: storing or passing it (`take(move a)`, `Res mine = move a;`),
  `?` (it takes the value, or hands the error on), a method that takes `move self` or
  `copy self` (as `or`, `ok` and `error` do), `heap`, a `move` capture of a `heap`
  closure, a part of a tuple or an array, `return` and the value of a block. Use
  `deep`, `switch by` to look inside, or pass the reference on.
- A value that owns nothing is simply copied out, also by `move`. It refers to what
  that value refers to, not to the place it was in. For a generic `T` this is checked
  where the function is used: "`opt_or` copies its `T`, but a `String` owns a
  resource and cannot be copied".

A value and itself:

```
n.view = (ref n.name).as_str();     // error
text = text[2..(ref text).len()];   // fine: `text` views what it viewed before
```

- A value cannot keep a reference to itself or to a part of itself: it is moved and
  changed as a whole. This holds for an assignment to a part (`n.view = ...`), to the
  whole (`n = new Node(..., (ref n.name).as_str())`), and for a call that keeps an
  argument in its receiver (`(borrow list).push((ref list[0]).as_str())`).
- What a `str` or a slice views is not the variable that holds it.

Module-level variables:

```
mut List<String> items = new List<String>();

void grow() { (borrow items).push(new String("more")); }

ref String r = ref items[0];
grow();                 // error: `grow` may change `items`, but `r` still refers into it
println(ref r);
```

- A reference into a `mut` module-level variable is followed like one into a local
  variable: while it is in use, the variable cannot be changed.
- No call may happen while it is in use that may change the variable. What a call may
  change is worked out from the code: the `mut` module-level variables a function
  borrows for changing, moves or assigns to, and those of every function it calls; a
  method of an interface counts as all its implementations; operators, `deep`, `for`
  over an iterator and texts with values count as the methods they call; every `drop`
  counts everywhere; a call of a function value may change anything. That holds also
  for a parameter or a variable that has the name of a function of the program: the
  variable is what is called.
- Such a reference cannot be handed back, nor kept in what the caller lent: the caller
  cannot see when the variable changes.

Slices that change:

```
mut int[] part = (borrow numbers)[0..2];
part[0] = 10;                               // fine
int[] seen = (ref numbers)[0..2];
seen[0] = 10;                               // error: made with `ref`
void double_all(borrow int[] items) { items[0] = items[0] * 2; }
```

- `ref` or `borrow` of an array, or of a slice, where a slice is wanted
  (`holder.items = ref items;`) is a view of it, whatever its elements own: nothing is
  taken out of the reference.
- What a slice views is changed through it (`items[0] = v`, `borrow items[0]`,
  `borrow items` handed to a call) only if the slice was made with `borrow`: from a
  `borrow` of an array or a list (`(borrow numbers)[0..2]`,
  `(borrow list).as_mut_slice()`). A slice made from a `ref` only reads. A slice made
  in `unsafe` with `slice_of` refers to nothing the checker follows, and is changed
  through as its variable allows.
- A slice that a parameter holds only reads: a parameter passed by `copy` or `move`,
  or a field of any parameter. A parameter that is a `borrow` of a slice
  (`borrow int[] items`) can change what it views; to hand one over, the caller's
  slice must have been made with `borrow`.
- A slice made by a call of what it only reads, like `(ref list).as_slice()`, is not
  changed through, not even right where it is made: `sort(borrow (ref
  list).as_slice())` is refused, as it is for such a slice kept in a variable;
  `sort(borrow (borrow list).as_mut_slice())` is fine.
- `Arena::slice` takes the arena by `ref`, so what it hands out only reads.

Limits:

- Borrows are tracked per field: `borrow a.x` and `ref a.y` can be held side by side,
  and so can two fields of `self`. Borrowing a field is in the way of borrowing,
  changing or moving the whole value, and the other way round. The elements of an
  array or a list are not told apart: `xs[0]` and `xs[1]` count as all of `xs`.
- What a `heap` value holds is followed like a field of the place that holds the
  value: `*boxed` is the part `boxed` is, and `(*boxed).name` the part `boxed.name` is,
  also when the `heap` value is in a field (`(*holder.boxed).name`), in a container
  (`(*boxes[0]).name`), behind a `ref` or `borrow` variable, or of an interface or a
  closure. A reference into it keeps `boxed` from being given a new value, moved or
  changed there while the reference is in use, and nothing is changed through it that
  could not be changed through `boxed.name`.
- What is behind a `ptr<T>` is not tracked. `unsafe` code is responsible for it. It is
  not the variable that holds the pointer: writing through the pointer (`bag[0] =
  ...`) and borrowing what it leads to for changing (`(borrow bag[0].items).push(1)`)
  need no `mut` on that variable, also when it is a `ref`.
- Inside a generic function, a value of a generic parameter is taken to be a view: it
  may refer to what the arguments refer to. Its type may also be one whose `drop`
  reads what it refers to, so it uses its references until it is released, at the end
  of its block, as such a value does (see "Borrows" above); so does a value that holds
  one, like a `List<T>` or a `T?`. Where the function is used, the types are known.
- What the arguments of one call refer to is kept as one: a call that may keep `value`
  in `list` keeps all that the argument `value` refers to.

## Functions and blocks

```
float32 area(ref Shape s) {
    return switch by s {
        Shape::Circle r  => { 3.14159 * r * r; }
        Shape::Rect size => { size.x * size.y; }
    };
}
```

- Return type first, then name.
- A function that returns a value must end with `return`. The value of the last statement
  of a function body is not returned implicitly. It may instead end with something that
  does not come back: a `while true` without a `break` of its own (a `break` inside a
  loop in it belongs to that loop), or a call of `panic`. `true` must be written out:
  a condition that only happens to hold does not count.
- A call of the built-in `panic` does not come back, like a `return`: it fits where a
  value of any type is wanted (`default => panic("no such device"),` as a branch whose
  value is used, `int n = panic("...");`), and nothing after it is checked for moves,
  since nothing after it runs. There is no type for this that a program can write; it
  is what `return`, `break` and `continue` already are. A function of the program
  that calls `panic` is not such a call: calling it counts as coming back.
- Blocks are expressions; the value of a block is the value of its last statement.
- `switch by` must be exhaustive. An arm `Variant name => ...` binds the payload;
  `Variant (a, b) => ...` binds several values; `Variant => ...` binds nothing.
  `default => ...` is the catch-all arm. An arm body is a block, or an expression
  followed by `,`. Literals (`1`, `"x"`, `true`) are patterns too, and so are constants.
- `switch by` over an enum must name every variant or have `default`; over an enum with
  numbers it needs `default`, since the number may be none of the variants; over a
  `dynamic<...>` only the listed variants may and must appear; over a tuple, every
  combination of the cases of its parts (see "Optional values and errors"); over other
  values (except `bool` with both cases) it needs `default`.
- `if` and `switch by` branches may have different types when the value is not used.
  Where the value goes somewhere with a type (a `return`, a variable declared with its
  type, an assignment, an argument of a call), each branch is checked against that
  type and converted to it, as a `return` of it would be: in a function that returns
  `int!Problem`, `return switch by code { 0 => 7, default => Problem::Empty, };` is
  `return 7;` or `return Problem::Empty;`. A branch that does not fit is shown where it
  is. An `if` without `else` gives no value.
```
for (String name in ref names) { println(ref name); }             // a view of each
for (ref Person who in ref people) { show(ref who); }             // a `ref` of each
for (borrow String name in borrow names) { (borrow name).push_str("!"); }
for (mut int x in ref numbers) { x += 1; }                        // a copy, changed here
for (String word in (borrow words).drain()) { (borrow kept).push(move word); }
```

- `for` is always a for-each: `for (int index in 0..n) { ... }`. The loop variable is
  declared with its type. A variable used as the collection needs a mode:
  `for (uint8 b in ref bytes)`.
- A loop that walks places (an array, a slice, a list, anything with `len` and `at`)
  gives a view of each element: the collection keeps owning it, so the variable is
  not moved out and not kept past its round.
- Written `ref T`, the variable is a reference to the element in its place. Written
  `borrow T`, it is one that changes the element there; the collection is then given
  with `borrow`, and its elements must be ones that can be changed in their places:
  not those of a `Set`, not the keys of a `Map` (its `entries()` only read), and of a
  generic `C` only if `C` is `Contiguous` or `Associative`.
- `mut T` makes the variable changeable. Of a loop that walks places this is only for
  a `T` that can be copied bit by bit (numbers, `str`, plain types): changed, a view of
  an element that owns memory would leave the collection with memory that is gone.
  `ref` and `borrow` variables are never `mut`. Changing the variable of a range
  changes where the loop goes on.
- A loop that takes values with `next` (`drain()`, `each()`, an `Iterator` of the
  program) gives the variable the value of its round, which it owns: it may be `mut`
  and moved on, and it is not a `ref` or `borrow`. A range gives numbers, never a
  reference.
- A collection given by value, made there or moved in (`for (String s in move names)`),
  belongs to the loop and is released when the loop ends; its elements are views too.
- The variable is never written `move`, `copy` or `deep`: to take the values out of a
  collection, loop over `(borrow values).drain()`.
- Control flow: `if`, `else`, `while`, `for`, `break`, `continue`, all usable as expressions.

### The order things are worked out in

```
xs[0] = grow(borrow xs);            // `grow` first, then `xs[0]`: the value goes where element 0 is now
xs[0] += grow(borrow xs);           // the same; then `xs[0]` is read, added to and written
int n = xs[0] + grow(borrow xs);    // `xs[0]` is read before `grow` runs
```

- Operands are worked out from left to right: the receiver of a method and then its
  arguments, what is called and then its arguments, the parts of `new`, of an array
  and of a tuple, the two sides of an operator, the parts of a text with values, what
  is indexed and then the index.
- A number, a character or a `str` is read as soon as it is worked out. A place that
  an operand hands on by reference (a `ref` or `borrow` argument or receiver, the left
  side of an operator of a type of its own, what is indexed) is found when it is
  worked out, and used later, by the call, the operator or the index.
- `place = value` works out the value first, then the place, and then stores the
  value. If the place holds a value that has something to release, that old value is
  released after both are worked out, right before the new one is stored; nothing
  reads it in between.
- `place += value` and the other `op=` work out the value first, then the place; then
  the place is read, combined with the value, and written. On a type of its own this
  is `place = place + value` with the place found once: the method gets both by `ref`.
- The borrow checker checks in this order: what is worked out first stays as it is
  until it is used (see "Borrow checking").

## dynamic

`dynamic<...>` asks the compiler to generate one specialised copy of the code
per enum variant, the way generics do per type. It trades compile time for
run time.

- As a parameter: `float32 area(ref dynamic<Shape> s)` compiles to one function per variant.
  A caller that knows the variant statically calls the specialised function with no branch;
  otherwise it branches once and then calls it.
- As a local: `dynamic<Shape::Circle, Shape::Rect> x = s;` branches once at that line and
  compiles the rest of the function once per variant.
- `dynamic<Shape>` is shorthand for all variants of `Shape`.

## Function values

A function can be used as a value: stored, passed to another function, and called.

```
int double(copy int n) { return n * 2; }

int apply(copy function<int(copy int)> f, copy int value) {
    return f(copy value);
}

function<int(copy int)> chosen = double;
show(apply(double, 21));
show(chosen(4));
(borrow numbers).sort_by(descending);
```

- The type is `function<Result(mode Type, ...)>`: the result first, then the passing mode
  and type of each parameter, as in a declaration without the names.
- The name of a function without a call is that function as a value. Two function types
  fit only if results, modes and types are the same.
- A function value is called like a function. One held in a field is called as
  `(button.on_press)(50)`.
- Function values can be compared with `==`, and copied freely.
- A generic function, a function of C declared in an `extern` block, a function
  declared `unsafe` and a function whose lifetimes let it keep something (see
  "Lifetimes") cannot be used as values; wrap them in an ordinary function. A function
  declared `extern "C"` with a body is a value of type `extern function<...>` (see
  "Unsafe and C interop"), and fits a plain `function<...>` too, unless it is declared
  `unsafe extern "C"`.

### Closures

A closure is a function written where it is used. It is a function value like any other.

```
int limit = 5;
mut int total = 0;

List<int> small = keep(ref numbers, function bool(copy int x) with (copy limit) { return x < limit; });
each(ref numbers, function void(copy int x) with (borrow total) { total += x; });

function<int(copy int)> square = function int(copy int x) { return x * x; };
```

- It is written `function Result(parameters) with (captures) { body }`: a declaration
  without a name. The result may carry a mode, as in `function ref Item(...)`.
- The body sees its parameters, what it captures, and everything at module level. A
  variable of the function around it is out of reach unless it is listed after `with`.
  Nothing is captured silently.
- Each capture says how: `copy name` takes the value as it is now, `ref name` reads the
  variable, `borrow name` may change it. `self` can be captured the same way. Inside the
  body the name behaves like a parameter passed with that mode. A closure cannot own a
  value, so there is no `move` or `deep` capture.
- No memory is allocated. What a closure captures is kept in the function that makes it,
  so a closure that captures something cannot leave that function: it cannot be returned,
  and one made inside a loop cannot be kept past the round of the loop that made it. It
  can be passed down to any function that is called. A closure that captures nothing is
  a plain function and can go anywhere.
- A variable captured with `ref` or `borrow` stays borrowed for as long as the closure is
  used, by the same rules as a reference: while a closure holds `borrow total`, `total`
  cannot be read or changed directly.
- A closure may store what it captures in another of its captures: the place that
  makes the closure counts as keeping each in the others. It keeps nothing of its
  parameters, as a call of a function value keeps nothing: what a parameter points to
  lives for one call.
- A closure made with `heap` owns what it captures and can go anywhere:

  ```
  heap<function<String(ref str)>> make_greeter(move String greeting) {
      return heap function String(ref str name) with (move greeting) {
          return format "{greeting}, {name}!";
      };
  }

  heap<function<String(ref str)>> hello = make_greeter(new String("Hello"));
  println(ref hello("hkl"));
  ```

  `heap` in front of the closure says that an allocation is made; the captured values
  live in it, and it is freed, with what it took over, when the `heap<function<...>>`
  dies. Such a closure may capture with `move`: the value is the closure's from then
  on and can be read inside, not moved out again, because the body may run many times.
  It is called like a function. `*boxed` is the plain function value, for passing to
  something that takes a `function<...>`; it is only good while `boxed` is. `ref` and
  `borrow` captures are still followed by the borrow checker, so a `heap` closure that
  refers to a local variable cannot leave its function either.
- In the generated code a function value is a pair: a pointer to the code and a pointer to
  what was captured, which the code takes as a hidden first argument. For a plain
  function the second pointer is null.

## Optional values and errors

| Sugar | Long form | Meaning |
|---|---|---|
| `T?` | `failable<T>` | A `T` or nothing |
| `T!` | `errorable<T, Error>` | A `T` or a built-in `Error` |
| `T!E` | `errorable<T, E>` | A `T` or a custom error `E` |

- There is no null: a value that may be missing is a `T?`. Only a raw `ptr<T>` can
  point at nothing, `null<T>` (see "Unsafe and C interop").
- The error type `E` is any type: the built-in `Error`, an enum of the program
  (`int!ParseError`, `int!codes::Problem`), a number (`List<uint8>!int32`, a code of
  C), a `ptr<T>` or anything else `errorable<T, E>` takes. What stands after `!` is
  read as a type without `?`, `!` and `[]` after it: those belong to the whole type, so
  `int!Error?` is a `(int!Error)?` and `int!int32[2]` an array of two `int!int32`.
  `(` right after `!` starts no type: in `function<int!(copy int)>` it starts the
  parameters of a function whose result is an `int!`. An error type that needs `?`
  or `[]` itself is written in the long form, `errorable<int, Error?>`.
- A value of the type `E` itself is the error, also where it would fit `T` too: in a
  function that returns `int!int32`, `return code;` with an `int32 code` is the
  error, while `return 5;` and `return count;` with an `int count` are values.
- `none` is the empty value of a `T?`.
- Optionals nest: an `int??` is an `int?` or nothing. A value that is itself a `T?`
  where a `T??` is wanted is wrapped like any `T` where a `T?` is wanted, so
  `int?? outer = inner;` with an `int? inner` that is `none` is `some none`, not
  `none`. The `none` written out where an `int??` is wanted is the outer `none`. The
  same holds where a generic `U?` gets an optional for `U`, and for `T?!E` and
  `(T!E)?`.
- A function returning `T!E` may `return` a `T` or an `E`: `return Error::NotFound;`.
- `Error` is a built-in enum: `OutOfMemory`, `NotFound`, `PermissionDenied`,
  `InvalidArgument`, `Io`, `Cancelled`, `Closed`, `AlreadyExists`, `TimedOut`,
  `ConnectionRefused`, `ConnectionLost`, `AddressInUse`, `InvalidData`, `Unsupported`.
- Postfix `?` on an expression propagates the failure to the caller.
- A call whose `T!E` is not used, as in `risky();`, loses the error without a word,
  so it is a warning: "the `void!` this call gives is not used, so an error it gives
  is lost: pass it on with `?` or look at it with `switch by`".
- `switch by` looks inside instead of passing the failure on. A `T?` has the cases `some`
  and `none`; a `T!` has `ok` and `error`. A name after the case stands for the value it
  carries. Both cases must be handled, or a `default` given.
- A pattern can hold patterns. What follows a variant or a case is a name, `_`, a
  literal, or another variant or case: `Maybe::Just Shape::Circle r`, `Token::Number 0`,
  `some 4`, `ok Shape::Empty`, `Tree::Branch (Tree::Leaf a, right)`. A value in a
  `heap<T>` is matched as the `T` it holds. A name alone as a whole arm takes everything
  else, like `default`, and names it.
- A tuple is matched part by part, with a pattern for each part in parentheses:
  `(0, _)`, `(some x, none)`, `some (a, b)` of a `(int, int)?`, `((a, b), true)`. A
  tuple has two parts or more, and the pattern has as many. A variant that carries a
  tuple is matched as `Holder::Two ((a, b))`: `Holder::Two (a, b)` names the values of
  a variant that carries two.
- Arms are tried in the order written. Every case must be handled by the arms taken
  together: `Maybe::Just true` and `Maybe::Just false` cover `Maybe::Just`, while
  `Token::Number 0` alone does not cover `Token::Number`. Of a tuple, every
  combination of the cases of its parts must be taken: the message names one that is
  not, "missing `(some _, none)`".

```
String describe(copy int? a, copy int? b) {
    return switch by (a, b) {
        (some x, some y) => format "both {x} and {y}",
        (some x, none)   => format "only {x}",
        (none, some y)   => format "only {y}",
        (none, none)     => new String("neither"),
    };
}

switch by (borrow name, age) {
    (some text, some years) => { (borrow text).push_str(ref format " is {years}"); }
    default => {}
}
```

- A tuple written right after `switch by` is not made: each part is matched where it
  is, as if it were switched over alone, so `switch by (a, b)` copies nothing and
  takes nothing, whatever `a` and `b` own. The names in the pattern of a part follow
  how that part is given, as below: `switch by (borrow name, age)` has `borrow` names
  in `name` and `ref` names in `age`, and `(move a, move b)` names that own. The parts
  are given together, as the arguments of a call: one part cannot change what another
  part looks at ("`name` is matched twice in one `switch by`, and one of the parts
  changes it"). An arm takes them with a pattern of parts, or with `default` or `_`;
  no one name takes them all.

```
switch by divide(a, b) {
    ok value  => { show(value); }
    error why => { println("failed"); }
}

int size = switch by find(items, 3) {
    some index => index,
    none       => 0,
};
```

- `some`, `ok` and `error` are only special at the start of a `switch by` arm; elsewhere
  they are ordinary names.
- What a name in an arm is depends on how the value is switched over:
  - `switch by x` or `switch by ref x`: each name is a `ref` to what it names inside
    the value. It can be read, passed on and, where the value comes from the caller,
    returned; it can be neither changed nor taken.
  - `switch by borrow x`: each name is a `borrow` of what it names. Assigning to the
    name, or to a field of it, changes the value itself: `Kind::Closure c => { c.owning = true; }`.
    While the names are in use, `x` cannot be used in any other way.
  - `switch by move x`, or over a value that nothing else keeps (the result of a call,
    a new value): the names own what they name and can be handed on with `move`.
    What the arm that matches gives no name is released, and `x` cannot be used
    afterwards. A value whose type has its own `drop` is not taken apart this way.
- Where a `switch by` would only pick the value or another one, a method says it:

  ```
  int age = find(ref ages, "ann").or(0);          // the value, or another in its place
  if (ref found).is_some() { ... }
  int size = parse(ref text).or(-1);              // a `T!` as well; the error is dropped
  E? why = attempt().error();
  ```

  - A `T?` has three methods (they are written in the built-in file with `extend<T>
    T?`): `is_some()` and `is_none()` say whether there is a value, and `or(fallback)`
    gives the value, or `fallback` if there is none.
  - A `T!E` has `is_ok()` and `is_error()`, `or(fallback)`, which gives the value or
    `fallback` and drops the error, `ok()`, which gives the value as a `T?`, and
    `error()`, which gives the error as an `E?`.
  - `or`, `ok` and `error` take the value they are called on: written on a variable
    they need `move` or `copy`, as in `(move maybe).or(0)`; on the result of a call
    they need nothing. What is not handed back is released. Nothing is allocated.
    On a reference they copy the value out, so there they work only for a value that
    owns nothing: `(ref counts).small().or(0)` is fine, `(ref h).name().or(...)` of a
    `String?` is an error.
  - They work in generic code like any method, and one after the other:
    `first().or(second().or(0))`.
- `replace(borrow place, value)` puts a new value in a place and hands back the one that
  was there. It is how a value is taken out of a field or an element, where something
  has to stay: `List<Diag> found = replace(borrow parser.diags, new List<Diag>());`.
- When `?` crosses from one error type to another, the target type must implement the
  built-in `From<E>` interface; `?` calls it. Without it, the mismatch is a compile error.

```
int! main() {
    mut Memory buf = new Memory(1024)?;
    return 0;
}

extend ConfigError with From<Error> {
    ConfigError from(move Error e) { return ConfigError::FileProblem(e); }
}
```

## Interfaces and extensions

`interface` declares a set of methods (Rust's trait). `extend` adds methods to
a type, or implements an interface for it.

```
interface HasArea {
    float32 area(ref self);
}

extend Shape with HasArea {
    float32 area(ref self) { ... }
}

extend Vec2 {
    float32 length(ref self) { ... }
}
```

- Generics are monomorphised and bounded by interfaces: `T max<T: Ordered>(copy T a, copy T b)`.
  The rules for both are collected in "Interfaces and generics in detail".
- A generic extension declares its parameters after `extend`: `extend<T: Ordered> List<T> { ... }`.
- An interface lists required interfaces after `:`: `interface Ordered: Equal { ... }`.
- An `extend ... with I` block must contain exactly the methods of `I`; methods with a
  body in the interface are optional. In such a body `Self` is the type the method is
  used for, as in one written in the `extend`: `self = Self::made(n)?;` and `Self old
  = replace(borrow self, ...)` work for every type that implements `I`.
- Built-in interfaces: `Drop` (destructor), `Deepcopy` (enables `deep`), `From<E>` (error
  conversion), and `Zero` (every field zero is a value of the type; see "Zero").
- `extend Player with Deepcopy auto;` asks the compiler to generate the implementation.
  A deep copy reaches through what a value holds: a `heap<T>` gets an allocation of its
  own, and a `T?`, `T!E`, tuple or array has its parts copied.
  It requires every field to implement `Deepcopy`. Write the body by hand for special cases.

  ```
  String? copied = deep maybe;           // a `T?`, `T!E`, tuple, array or `heap<T>`
  (String, int) pair_copy = deep pair;   // copies every part that owns something
  heap<Shape> d = deep shape;            // error: a `heap<Shape>` cannot be deep-copied
  ```

  - `deep` works on a `T?`, a `T!E`, a tuple, an array and a `heap<T>` when every part
    in them can be deep-copied; the built-in `Error` of `T!` owns nothing and always
    can.
  - A `heap` value of an interface and a `heap` closure cannot be deep-copied: what is
    behind them is not known where the copy is made.
- `auto` works with every built-in interface. User interfaces can support it too; see
  "`auto` for your own interfaces".
- `extend` can also give methods to the shapes that are built in:

  ```
  extend<T> T? {
      int count(ref self) { ... }
  }
  extend<T: Add> T[] {
      T total(ref self, copy T start) { ... }
  }
  extend<A, B> (A, B) { ... }
  extend<T: Show> T[] with Described { ... }
  ```

  - The shapes are `T?`, `T!E`, a slice `T[]`, and a tuple of each number of parts.
    An array has the methods of a slice of its elements, and is passed as one.
  - A shape is extended for all its types at once, with generic parameters for its
    parts: a method written for `T?` is there for an `int?` and a `String?`. Two
    methods of one name cannot be given to one shape, also not for different parts.
  - A shape can implement an interface the same way; it then fits a generic parameter
    that asks for the interface. This is how the built-in shapes implement `Show` and
    `Hash`.
  - A method that a shape does not have is an error: "a `int?` has no method named
    `doubled`".

## `auto` for your own interfaces

```
interface Weight {
    int weight(ref self);

    auto int weight(ref self) {
        mut int total = 0;
        for field in self {
            total += (ref field.value).weight();
        }
        return total;
    }
}

type Player { String name; int hp; }
extend Player with Weight auto;
```

- `auto` in front of a method in an interface says how `extend Type with Interface
  auto;` writes that method for a type. It is the `auto` version of the method with
  the same name, and has the same parameters and result.
- `for field in self { ... }` stands for its body once for every field of the type, in
  the order they are declared. Inside, `field.value` is that field of `self` (a place,
  so it takes a mode like any other) and `field.name` is its name as a `str`. The name
  before `in` is yours to choose.
- `type_name` is the name of the type as a `str`. For an enum, the loop runs over what
  the variant the value is in carries (`field.name` is "0", "1", ...), and
  `variant_name` is the name of that variant; for a `type` it is empty.
- `type.is_enum` is `true` for an enum and `false` for a `type`, known when the
  program is compiled: an `if` whose condition is made of it keeps only the branch
  that is taken, so the other one is not checked for that type. `new Self()` makes a
  value of a `type`; for an enum it is an error ("an enum value is made from a
  variant, like `Mode::Variant(...)`, not with `new`: ..."), so an `auto` method that
  is written for both says `if type.is_enum { ... } else { return new Self(); }`.
- `new Self()` in an `auto` method is the zero of each type it is written for, made
  on purpose: unlike `new T()` elsewhere (see "Zero") it gives no info about the
  fields that are zero. A field without a zero is still an error.
- `for variant in type { ... }` goes through the variants of an enum; see "The variants
  of an enum" below.
- The names in an `auto` method are those of the file of the interface, as in any
  function written there: what it calls, the types it makes and the methods it uses
  are reached through the imports of that file, not of the file with the `extend`.
  It stands where the `extend` is, so it uses the fields of the type as a method
  written there does.
- A function or method that `auto` writes is one of the type like one written by
  hand: `extend Pair with Fill auto;` gives `Pair::made(1)` when `Fill` has an `auto`
  version of `made`.
- The written method is checked like one you wrote yourself. If a field cannot do what
  the body asks of it, the message is shown at the `extend ... auto;` line and names
  the field: "a `ptr<int>` has no method named `show`, in what `auto` writes for the
  field `raw` of `Handle`".
- A method of the interface that has a body is used as it is. One without a body and
  without an `auto` version means the interface cannot be implemented with `auto`.
- `Show` from `std::string` has an `auto` version: `extend Player with Show auto;`
  makes `format "{player}"` give `Player { name: Ann hp: 10 }`, and an enum
  `Shape::Circle { 0: 3 }`. A type without fields and a variant that carries nothing
  are their names alone: `Empty`, `Status::Ok`.

### The variants of an enum

```
interface Choice {
    Self? choice(ref str name);
    String choices();

    auto Self? choice(ref str name) {
        for variant in type {
            if variant.name == name {
                return variant.value;
            }
        }
        return none;
    }

    auto String choices() {
        mut String out = new String("");
        for variant in type {
            (borrow out).push_str(ref format "{variant.name} = {variant.number};");
        }
        return out;
    }
}

enum Level: uint8 { Low = 1, High = 9 }
extend Level with Choice auto;

Level? level = Level::choice("High");         // Level::High
String all = Level::choices();                // "Low = 1;High = 9;"
```

- `for variant in type { ... }` in an `auto` method stands for its body once for every
  variant of the enum the method is written for, in the order they are declared. It
  needs no value of the enum, so a method without `self` can use it. The name before
  `in` is yours to choose, and it is no value itself. Inside:
  - `variant.name` is the name of the variant, a `str`.
  - `variant.value_count` is how many values it carries, an `int`, 0 for none.
  - `variant.number` is its number in an enum with numbers, of the type of number the
    enum has. In any other enum it is an error.
  - `variant.value` is the value of a variant that carries nothing, as `Level::High`
    is. It is made there, so it has no mode.
  - `variant has json` and `variant.json.name` read an annotation on the variant, as for
    a field (see "Reading from `auto`").
- A variant that carries something is made of what it carries, which the method has to
  give. `for part in variant { ... }` inside the loop is an expression: its body gives,
  as a block does with its last expression, the value for each thing the variant
  carries, in their order, and the whole is the variant made of them:

  ```
  interface Made {
      Self made(copy int start);

      auto Self made(copy int start) {
          for variant in type {
              if variant.value_count > 0 {
                  return for part in variant { value_for(start + part.index); };
              }
          }
          panic("no variant carries anything");
      }
  }

  T value_for<T: Start>(copy int n) { return T::start(copy n); }

  enum Shape { Empty, (int, float) Circle }
  extend Shape with Made auto;                // Shape::Circle(value_for(start), value_for(start + 1))
  ```

  `part.index` is the place of the part, from 0, and all there is to say about it. Its
  type is not named: it is what the value must be, so a generic call in the body takes
  its `T` from there, also through `?`. What the body gives is checked as in
  `Shape::Circle(..., ...)` written out: its type, what it moves (a value moved into
  one part is gone for the next), and `?` or `return` in it leaves the method, with the
  parts made before released.
- Each variant has one way to be made: `variant.value` for one that carries something is
  an error at the `extend`, and so is `for part in variant` for one that carries
  nothing: "`Shape::Circle` carries a value, and `variant.value` is the value of a
  variant that carries nothing: ...". `variant.value_count` is known when the program is
  compiled, so `if variant.value_count == 0 { ... } else { ... }` keeps for each variant
  only the branch that fits it. A comparison of `variant.name` is made while the program
  runs, and both branches are checked.
- For a `type`, the loop over the variants is an error at the `extend`; `if type.is_enum
  { ... }` keeps it for enums.
- The loops over the fields and over the variants are not written inside one another;
  `for part in variant` stands in the loop over the variants.
- `Variants` of `std::variants` is such an interface, for programs that want the variants
  as values:

  ```
  import std::variants;

  enum Level { Low, High }
  extend Level with Variants auto;

  List<Level> all = Level::variants();               // in the order they are declared
  Level? found = Level::variant_named("High");       // `none` for no such name
  str name = (ref Level::High).variant_name();       // "High"
  ```

  It is for an enum whose variants carry nothing: the others are refused at the
  `extend`. A number that is none of the variants, which an enum with numbers may hold
  when its value comes from C, has an empty name.

### A type made of parts

```
interface Part {
    void update(borrow self) {}
}

interface Parts {
    void update(borrow self);
    void each(borrow self, copy function<void(borrow Part)> visit);

    auto void update(borrow self) {
        for field in self {
            (borrow field.value).update();
        }
    }

    auto void each(borrow self, copy function<void(borrow Part)> visit) {
        for field in self {
            visit(borrow field.value);
        }
    }
}

type Cart { Wheel left; Wheel right; Seat seat; }
extend Cart with Parts auto;

type Vehicle<P: Parts> { int number; P parts; }
```

- This is how a type is put together from parts that are known when the program is
  compiled, where a `List<heap<Part>>` holds parts that are only known while it runs.
  The interface says with `auto` what is done with all parts; a type lists its parts
  as fields and gets the methods with one line.
- What `auto` writes calls every field as the type it is, so the calls are direct
  and the compiler can put them in line. Nothing is allocated and nothing is looked
  up.
- A field is also there under its name, with its type: `cart.left.turns`. Nothing has
  to be asked or searched for.
- Inside the loop a field fits where a value of the interface is wanted:
  `visit(borrow field.value)` hands every part on as a `borrow Part`, for code that
  does not know the types.
- Code that works for every such type takes it as a generic parameter with the
  interface as its bound: `Vehicle<P: Parts>`. It is compiled once for every set of
  parts it is used with.
- A field that cannot do what the loop asks is an error at the `extend ... auto;`
  line that names the field, as for every `auto`.
- `examples/components.hkl` shows both ways side by side.

## Annotations

```
public annotation json(str name = "", bool skip = false) on type, field;

@json(name = "config-v1")
public type Config {
    @json(name = "listen-port") int port;
    @json(skip = true) String cache;
    int retries;
}
```

An annotation is data that a program writes on its declarations, for code that
`auto` writes to read. With an `annotate` function in its body, it also checks what
it is written on, and adds code to the program, while the program is compiled.
The `@json` of `std::json` is such an annotation, read by the `auto` version of its
interface `Json` (see "JSON"); the declarations here are examples of their own.

### Declaring

- `annotation name(parameters) on places;` declares one. Its name is lowercase, and
  it is among the names of values of its module: no function or variable there has
  the same one. `public` and `private` work as for every declaration, and so does
  importing: a file reaches an annotation through its own imports and what they pass
  on with `public import`, as it reaches a type.
- A parameter has a type, a name, and maybe a default after `=`: `str name = ""`. It
  has no mode: its value is written where the annotation is used. The types are the
  numbers, `bool`, `char`, `str`, and an enum whose variants are numbers (see "Type
  declarations"). A default is a constant of the type of the parameter.
- An annotation without parameters leaves out the parentheses: `annotation marker on
  field;`.
- `on` lists where it may be written, with commas between them: `variable` (a
  module-level variable or one in a function), `field`, `variant` (of an `enum`), `type`
  (a `type` or an `enum`) and `function` (also a method in an `extend` block). `on` is a word of its
  own only there.
- A declaration ends with `;`, or has a body after the places: `compile void
  annotate(ref Meta m) { ... }`, and other `compile` functions that help it, which
  the compiler runs where the annotation is used (see "What an annotation does:
  `annotate`" below). Every function in the body is `compile`.

### Using

```
@note(text = "runs it")
@marker
void run() {
    @limit(low = 2) mut int count = 3;
}

extend Point {
    @marker
    int sum(ref self) { return self.x + self.y; }
}
```

- `@name` or `@name(values)` stands before a declaration, a field, a variant of an enum
  (`enum Level { @json(name = "low") Low, @json(name = "n") int Number }`) or a variable,
  before `public` and `private`; several may stand one after another. An annotation
  of another module may be written with the module in front: `@marks::tag`.
- The values are positional, in the order of the parameters, or named, `name =
  value`; positional ones come first. Every parameter without a default gets a value,
  none gets two.
- A value is a constant: a literal, a `const`, or their arithmetic, worked out when
  the program is compiled, as the value of a `const` is. It must fit the type of the
  parameter: `@sized(300)` for a `uint8` is "300 does not fit in a `uint8`, which
  holds 0 to 255". A parameter that is an enum gets one of its variants:
  `@limit(case = Case::Upper)`.
- Each of these is an error: a name that is no annotation, or one that this file
  cannot reach; an annotation on a place its `on` does not list ("`@range` is not
  written on a variable: it is declared `on field`"); the same annotation twice on
  one place; a value too many, a name that is no parameter, a parameter given twice,
  one without a default and without a value; a value that is not a constant or not
  of the type. An annotation is not written on an `import`, an alias, an interface or
  its methods, an `extend` block (but on the methods in it), a declaration of C or a
  namespace, nor before a `when`: on the declarations inside it.

### Reading from `auto`

```
interface Keys {
    String keys(ref self);

    auto String keys(ref self) {
        mut String out = new String("");
        if type has json {
            (borrow out).push_str(type.json.name);
        }
        for field in self {
            if !(field has json && field.json.skip) {
                (borrow out).push_str(" ");
                if field has json && (ref field.json.name).len() > 0 {
                    (borrow out).push_str(field.json.name);
                } else {
                    (borrow out).push_str(field.name);
                }
            }
        }
        return out;
    }
}

extend Config with Keys auto;   // "config-v1 listen-port retries"
```

- In an `auto` method, `field has json` says whether the field of a `for field in
  self` loop carries `@json`, and `type has json` whether the type does. Both are
  known when the program is compiled: what `auto` writes for each field has `true` or
  `false` there.
- `field.json.name` is the value `@json` gives its parameter `name` on that field,
  the value written or the default, as a literal of the parameter's type;
  `type.json.name` is that of the type. A value is read only where the code runs for
  a field or type that carries the annotation: in the body of an `if` whose condition
  is `field has json`, or has it joined with `&&` (`if field has json &&
  field.json.skip`), and after `field has json &&`. Anywhere else it is an error:
  "`field.json` is read only where `field` is known to carry `@json`: inside `if
  field has json { ... }`". A field has no defaults of an annotation it does not
  carry.
- Where a field does not carry the annotation, that code is left out of what `auto`
  writes for it: the body of such an `if`, and what follows `field has json &&`. So
  it is not checked for that field either.
- In the loop over the variants of an enum, `variant has json` and `variant.json.name`
  are the same for the variant (see "The variants of an enum").
- More generally, a condition made of `field has json`, `variant has json`, `type has
  json`, the values `field.json.name`, `variant.json.name` and `type.json.name` of an
  annotation that is carried, `type.is_enum`, `variant.value_count`, `variant.number`,
  literals, `!`, `&&`, `||`, `==`, `!=`, and `<`, `<=`, `>`, `>=` of whole numbers is known when the program
  is compiled, for each field, variant and type: `auto` writes its value, and of an `if` with
  such a condition only the branch that is taken. So `if !(field has json &&
  field.json.skip) { (ref field.value).to_json(); }` is not checked for a field with
  `@json(skip = true)`, whatever its type.
- What the variants of an enum carry has no annotations: `field has json` is
  `false` there. The variants carry them, and the enum itself as a type.
- `type` stands for the type in these forms only; `has` is a keyword, and asks
  only of the field of a loop over the fields, the variant of a loop over the variants
  or of `type`. The annotation is named
  as in the file of the interface, which imports the module that declares it.
- An annotation with an `annotate` (below) is read in the same way.

### What an annotation does: `annotate`

```
import std::meta;
import std::text;

public annotation json(str name = "", bool skip = false) on type, field {
    compile void annotate(ref Meta m) {
        if (ref m).is_field() && starts_with(ref m.field.type_name, "ptr") {
            (ref m).error("a pointer cannot be written as JSON");
        }
    }
}

type Handle {
    @json ptr<int> raw;     // error: `@json`: a pointer cannot be written as JSON
}
```

- `compile void annotate(ref Meta m)` in the body of an annotation is run by the
  compiler once for every use of the annotation, after the program is checked, with
  `m` describing the place the annotation is written on. Its file imports
  `std::meta`, which declares `Meta` and what it holds. It is `compile` code (see
  "Compile-time functions"): it does not use `unsafe` or reach outside the compiler,
  and a run has the same limits. What stops a run is an error at the annotation:
  "running `@stops` on `a`, `annotate` of `@stops` stopped: index out of range".
- The other functions of the body are `compile` too, and are called by their names
  from the functions of the body. Messages name them as the program does: "`helper`
  of `@sneaky` is a `compile` function and may not use `unsafe`".
- A body without `annotate`, or an `annotate` of another shape, is an error: "the body
  of `@empty` has no `annotate`: ...", "`annotate` of `@shaped` is declared `compile
  void annotate(ref Meta m)`: ...".
- In the functions of the body, `Meta` is `Meta<V>` of `std::meta` for that
  annotation: `m.values` holds the values the use gives the parameters, or their
  defaults, a field each, with the parameter's name and type: `m.values.skip` is a
  `bool`, `m.values.name` a `str`.
- `(ref m).written("name")` says whether the use writes a value for the parameter
  `name`, by its place or by its name: `@json(name = "")` writes it, `@json` takes
  the default. So a value written out that is the same as the default is told apart
  from one that is not written.
- `m` is read only. `(ref m).is_variable()`, `is_field()`, `is_variant()`, `is_type()`
  and `is_function()` say what the annotation is on; `m.name` is its name and `m.line`
  the line the annotation is written on. Of the five parts `m.variable`, `m.field`,
  `m.variant`, `m.type` and `m.function`, those that do not describe the place are empty: no name,
  nothing in their lists.
- `m.variable` (a `Variable`): `name`, `type_name` (as written), `mutable`, `changes`
  and `reads`, each a `List<Use>`. A change is the declaration with a value, `=`,
  `+=` and the like on the variable or a part of it (`x.count = 1`, `x[0] = 2`), and
  handing it on with `borrow` or `move`, also where a `mode` block gives it the mode;
  every other use is a read. They are the uses in the order they are written, after
  the declaration and where no other variable of the name hides it: in the function
  for a variable of a function, in every function of the program for a module-level
  one.
- A `Use`: `kind` (a `UseKind`: `Set`, `Assign`, `Borrow`, `Move`, `Read`, or `Return`
  for a `return`), `line` and `column`.
- `m.field` (a `Field`): `name`, `type_name`, and `annotations`, what it carries, each
  an `Annotation` with its `name`, its `parameters` and their `values` written as in
  the program (`"port"`, `3`, `true`). `(ref field).carries("json")` asks for one. On
  a field, `m.type` is the type it belongs to.
- `m.variant` (a `Variant`): `name`, `payload` (the types of what it carries, as
  written), `number` (its number in an enum with numbers, as a text, `"-1"`; empty in
  any other) and `annotations`; `(ref variant).carries("json")` asks for one. On a
  variant, `m.type` is its enum.
- `m.type` (a `TypeDescription`): `name`, `is_enum`, `fields` (a `List<Field>`, empty
  for an enum), `variants` (a `List<Variant>`, empty for a `type`), `methods` (the methods of the program's `extend` blocks for it, each a
  `Function`) and `annotations`. On a method, `m.type` is the type the method is for,
  if the program declares it.
- `m.function` (a `Function`): `name`, `parameters` (each a `Parameter` with `name`,
  `type_name` and `passing`, a `Passing`; `self` is not among them), `result` (its type
  as written, `void` if there is none) and `returns`, a `Use` for each `return` of its
  body, not those of a closure in it.
- `(ref m).error(text)` and `(ref m).warning(text)` say something at the annotation;
  `(ref use).error(text)` and `(ref use).warning(text)` at a use. The message names the
  annotation: "`@json`: a pointer cannot be written as JSON". An error stops the
  program from being built; `hklc check` and the language server show both.
- The functions of `std::meta` work only while the compiler runs `annotate`: run in a
  program, or for the value of a constant, they stop it.
- `type` and `function` are words of their own, but name a field: `m.type`,
  `m.function`, also in a type of a program.

### What an annotation adds: `code { ... }`

```
public annotation watch on variable {
    compile void annotate(ref Meta m) {
        for (Use use in ref m.variable.changes) {
            (ref use).after(code { show(ref $(m.variable)); });
        }
    }
}

public annotation timed on function {
    compile void annotate(ref Meta m) {
        (ref m.function).on_entry(code { Instant started = now(); });
        (ref m.function).on_exit(code { println(ref format "{$(m.function.name)}: {elapsed(ref started)}"); });
    }
}

void foo() {
    @watch mut int x = 2;     // built as: mut int x = 2;
    x = 3;                    //           show(ref x);
}                             //           x = 3;
                              //           show(ref x);
```

- `code { ... }` in the body of an annotation is a piece of code, a `Code` of
  `std::meta`. It is read where it is written, as statements or as declarations; a
  mistake there is an error there: "in this `code { ... }`: expected an expression,
  found `;`". It is never made of text.
- `$(value)` in it puts something in, where it is written, also between the braces of
  a `format` text: a `Variable`, `Field`, `Variant` (`$(m.type)::$(variant)`),
  `Function`, `TypeDescription` or `Parameter` puts its name; a `Name` (`new Name(format "{m.function.name}_calls")`) puts its text
  as a name, which must be one; a number, a `bool`, a `char` or a text puts a literal
  of it; a `Code` puts its tokens. A `TypeDescription` stands also where a type is
  written: `extend $(m.type) with Shown { ... }`, `new $(m.type)()`,
  `List<$(m.type)>`. `$(m.function.body)` is the body of the function,
  and goes only into what `wrap` gets. Anything else stops `annotate`: "`annotate` of
  `@listed` puts a `List<int>` into code, and `$(...)` puts in a name ...". At the
  start of a statement, `$(...)` that nothing follows as an expression stands for
  statements: `lock(); $(m.function.body) unlock();`.
- What a piece of code names is found where it is put, as if it were written there:
  `show` in the code of `@watch` is the `show` that the file of `foo` sees. A name
  that a file of another module has is reached as that file reaches it.
- What an `annotate` asks for is done to the program before the next one runs; once
  every one has run, the program is checked:
  - `(ref use).after(code)` and `(ref use).before(code)`: statements after or before
    the statement that holds the use. `(ref use).skip()` leaves that statement out.
  - `(ref m.function).on_entry(code)`: statements that run first. They are in a block
    of their own, so the body does not see what they declare; what `on_exit` adds
    does.
  - `(ref m.function).on_exit(code)`: statements that run whenever the function ends,
    at a `return`, at the end of its body and at a `?` that leaves it. The body moves
    into a function of its own, `name__body` (`name__body2` if there is one already),
    which the function calls with its parameters, each passed with its mode, between
    what `on_entry` and `on_exit` add, and whose result it hands back. A function that hands back a reference, a routine,
    a function of C and an `unsafe` one are not given an `on_exit`: "`@late`: `on_exit`
    is not put on `first`: it hands back a reference, which what `on_exit` adds would
    run after".
  - `(ref m.function).wrap(code)`: the body becomes `code`, with the body where
    `$(m.function.body)` stands, as a block of its own; it stands there once. A
    `return` in the body leaves the function there.
  - `(ref m).add_declaration(code)`: declarations after the declaration the
    annotation is on (for a variable of a function, after the function), in its file.
  - `(ref m.type).add_method(code)`: methods of the type, in an `extend` block of their
    own, with the type's generic parameters.
  - `(ref m.type).hide(ref field)`: the field is left out of the type. A field of
    another type is an error.
  What one `annotate` asks for is done in the order it asked: two statements after one
  line stand in that order.
- Annotations are applied one after another, each to the program as the ones before it
  left it:
  - Several on one place are applied nearest first: the one closest to the declaration,
    then each one above it. So in

    ```
    @timed
    @retry(times = 3)
    void load() { ... }
    ```

    `@retry` wraps the body, and `@timed` then puts its `on_entry` and `on_exit` around
    all attempts. Written the other way round, every attempt is timed.
  - Between places, the one written first comes first: the declarations of a file from
    top to bottom, those of a type before those of its fields or variants, those of a function
    before those of the variables in it. The files come in the order the program is
    loaded, the main file first.
- So `m` shows what the annotations before did: `m.type.fields` has no field that one
  of them hid, `m.type.methods` has the methods they added, `m.variable.changes` and
  `m.variable.reads` have the uses in code they added and none in a line they skipped,
  and `m.function` is the function as it stands: its `body` is what `wrap` and
  `on_entry` made of it, and after an `on_exit` it is the call of `load__body`, with
  one `return` (none if it gives nothing back). `load__body` itself is not among the
  methods of a type. The `line` and `column` of a use in added code are those of the
  place it was added at, and a message about it says so: "in what `@adds` adds after
  line 12: `@checks`: ...".
- What a later annotation puts before and after a line goes around what earlier ones put
  there.
- An annotation on something that one before it left out, as a field that is hidden or
  the declaration of a variable that is skipped, is not applied. An annotation in
  added code is only data: where it has an `annotate`, a warning says that it does not
  run.
- The functions that run, `annotate` and the `compile` functions it calls, are those the
  program has as it is written, whatever annotations do to them.
- Code that written code uses before an annotation adds it (a method that
  `add_method` adds, a variable that `add_declaration` adds) is there when the
  program is checked: the copy that `annotate` runs in leaves out the bodies of
  functions that are not `compile` where they do not check without it.
- Everything added is checked like written code: names, types, modes, borrows. A
  message about it is shown where it was added and names the annotation and the
  place: "in what `@watch` adds after line 12: expected `ref int`, found `ref
  String`", "in the methods `@broken` adds to `Box`: ...", "in what `@timed` adds at
  the end of `load`: ...". An annotation cannot make code that written code could not
  be, so it cannot make unsafe code.
- Hiding and skipping are checked: a hidden field that the program still uses is an
  error at the use and at the field ("`@public_only` hides the field `password` of
  `Account`, and this uses it", "`@public_only` hides this field, and line 27 uses
  it"); so is `new Account(...)`, which gives every field a value. A skipped line that
  declares a variable a later line uses is an error at both lines ("`count` is
  declared on line 16, which `@dropped` skips").
- `hklc expand file.hkl` prints the files of the program that are not of the standard
  library as they are built: with what annotations add, without what they leave out.
  Of a line that holds more than what is left out, the rest stays. The annotations
  themselves stay in the text too.
  The language server shows the same as notes in the text: the code added after or
  before a line, at the start and end of a function, the methods and declarations
  added, and what is skipped or hidden. A skipped line is struck through there and a
  hidden field faded, with the annotation that did it: "`@public_only` on line 8 hides
  this field".

## Values of an interface

```
interface Shape {
    int area(ref self);
    void grow(borrow self, copy int amount);
}

mut List<heap<Shape>> shapes = new List<heap<Shape>>();
(borrow shapes).push(heap new Square(3));
(borrow shapes).push(heap new Label(new String("abcd"), 2));

int measure(ref Shape shape) { return (ref shape).area(); }
measure(ref shapes[0]);
measure(ref some_square);
```

- An interface can be used as a type behind `heap`, `ref` or `borrow`: `heap<Shape>`,
  `ref Shape`, `borrow Shape`. Such a value is any value whose type implements the
  interface; which type it is is only known while the program runs. On its own an
  interface is not a type: it has no size.
- A value of a type that implements the interface fits where a value of the interface
  is wanted: `heap new Square(3)` as a `heap<Shape>`, `ref square` as a `ref Shape`,
  `borrow square` as a `borrow Shape`. A `heap<Shape>` passed with `ref` or `borrow`
  is a `ref Shape` or `borrow Shape`. Nothing is allocated by this; `heap<Shape>`
  needs a `heap` value to start from.
- In generic code, a value of a generic type fits the same way if the bounds of the
  type say that it implements the interface: with `<T: Shape>`, a `ref T` is a
  `ref Shape` and a `heap<T>` a `heap<Shape>`. Without the bound it is an error that
  names the bound to declare.

```
heap<Speaker> escape() {
    String s = new String("hello");
    return heap new Talker((ref s).as_str());   // error
}

heap<Speaker> boxed<T: Speaker>(move T value) { return heap move value; }
boxed(new Talker((ref text).as_str()));         // error: `T` refers to `text`
```

- A `heap` value of an interface hides the type behind it, and so what that type
  refers to: a value that refers to something cannot become one. "this value refers
  to `s`, so it cannot become a `heap` value of an interface".
- A value that refers to nothing can: one made of owned values, or of texts written
  in the program.
- In generic code a value of a generic parameter may become one. Where the function
  is used, that parameter must stand for a type that refers to nothing.
- The methods of the interface can be called on it, also the ones whose body is
  written in the interface, and the methods of the interfaces it requires: with
  `interface Component: EventHandler`, a `heap<Component>` has the methods of
  `EventHandler` too, and of what that requires in turn. A method cannot be called
  this way if it has generic parameters, uses `Self` besides `self`, or takes `self`
  by `move`, `copy` or `deep`, because that depends on the type behind the value:
  "`into_name` cannot be called on a value of the interface `Shape`: it takes
  `move self`, which needs the type behind the value". Use a generic parameter
  `<T: Shape>` where those are needed.
- A `switch by` over a value of an interface asks which type is behind it. An arm
  names a type that implements the interface, and may give the value a name:

  ```
  switch by borrow shapes[0] {
      Square square => { square.side = 4; }     // a `borrow Square`
      Label => { println("a label"); }           // no name: only the question
      default => {}
  }
  ```

  - The name is a `ref` to the value as its own type under `switch by x` and
    `switch by ref x`, and a `borrow` under `switch by borrow x`. The value stays
    where it is: it cannot be taken out, so a `switch by` over `move` of a
    `heap<Shape>`, or over one that nothing keeps, is an error that says to switch
    over `ref` or `borrow` of it.
  - The type is written like any type: `Square`, `geo::Point`, `Box<int>` (a generic
    type with its arguments; `Box<int>` and `Box<bool>` are two types), an alias, or
    a generic parameter of the function, which needs the interface as a bound:
    `int count<C: Shape>(ref List<heap<Shape>> shapes)` with an arm `C found => ...`.
  - A type that does not implement the interface is an error: "`Stranger` does not
    implement `Shape`, so the value is never one".
  - No list of types is ever complete, since any file can add one: the `switch by`
    needs a `default` arm, or a lone name, which takes everything else as a value of
    the interface.
  - The arms are tried in the order written, and an arm matches only the type it
    names, not one that holds or wraps it.
- In the generated code, the table that travels with the value starts with what
  releases a `heap` value and with a mark of the type, a constant that holds the
  type's name and exists once in the program. An arm that names a type compares that
  mark. Then come the methods: the interface's own, then those of each interface it
  requires.
- A `heap<Shape>` owns its value: when it dies the value is released the way its real
  type says, and the allocation is freed.
- This is the choice between the two ways to write code for many types: a generic
  parameter is compiled once per type and calls directly; a value of an interface is
  compiled once and looks the method up in a table that travels with the value.

## Interfaces and generics in detail

- Explicit generic arguments on a lowercase function need `::<`: `max::<int>(a, b)`.
  A method takes them the same way, after its name: `(ref room).bytes::<int>()`.
  They are as many as the function or method has generic parameters of its own (a
  lifetime may be left out); a method is not given those of its type, which come
  from the receiver. After an uppercase name, `<` opens them directly:
  `new List<int>()`.
- A call of a generic function checks its bounds: `max(true, false)` is rejected when `bool`
  does not implement `Ordered`. A generic caller must declare the bound itself (`<U: Ordered>`).
- A generic type checks its bounds wherever it is named: `Sorted<bool>` for `type Sorted<T: Ordered>`.
- Built-in types get an interface the same way as others: `extend int with Ordered { ... }`.
- A bound is satisfied by an interface that requires it: `U: Ordered` is enough where
  `Equal` is wanted, if `interface Ordered: Equal`.
- `extend T with I` must also implement every interface `I` requires.
- A method in `extend T with I` repeats the interface's signature: `self` mode,
  parameter modes and types, result mode and type. `Self` and `T` are interchangeable.
  It has one freedom: where the interface declares `borrow self`, the method may take
  `ref self`. Whoever may change a value may also read it, so the method fits every
  use of the interface.
- The built-in interfaces have fixed signatures: `void drop(borrow self)`,
  `T deepcopy(ref self)`, `T from(move E)`.
- Copying a generic value (`copy value`, or a `copy T` parameter) is allowed inside the
  function and checked at every call: the type the function is used with must be copyable.
  The requirement passes through generic callers.
- A `copy` parameter of a type that owns a resource is an error at the declaration; a
  `deep` parameter needs `Deepcopy`, for a generic `T` as the bound `T: Deepcopy`.
- An interface can have generic parameters: `interface Seq<T> { ref T at(ref self, copy int index); }`.
  A type implements it for some arguments, `extend<T> List<T> with Seq<T>` or
  `extend Bag with Seq<int>`, and an interface can require one with arguments,
  `interface Contiguous<T>: Seq<T>`, which the implementing type then implements as
  well. As a bound it is written with its arguments: `<T, C: Seq<T>>`.
- A method with a body in a generic interface works for every type that implements
  the interface: in the body, the interface's parameters are the arguments with which
  the type implements it. For a `List<int>` and `extend<T> List<T> with Seq<T>`, the
  `T` of a method of `Seq` is `int`. The same holds for the methods of an interface
  that the bound of a generic parameter requires.
- A generic argument that the result of a call names follows from the type the
  result is wanted as, also through `?`: in `List<int> items = json_decode(ref
  text)?;` the call gives a `T!JsonReadError` whose value is wanted as a `List<int>`,
  so `T` is a `List<int>`; the same for a `T?` and for an assignment, a `return` and
  an argument. Where a `T?` is wanted, the value of a `T!E` is that `T?`: `int? port =
  json_decode(ref text)?;` reads an `int?`, which may be `null`. A call that is the last
  expression of a block takes it from what the block is wanted as: `String name = {
  next_line()?; };`.
- A generic argument that only a bound names follows from the others: with
  `int count<T, C: Seq<T>>(ref C c)`, `count(ref list)` for a `List<int>` makes `C` a
  `List<int>` and, through how a `List<int>` implements `Seq`, `T` an `int`. It also
  follows through a generic parameter of the caller, from the caller's own bounds.
- A type can implement one generic interface for several arguments. Then a call
  whose argument follows from a bound cannot tell which is meant: "`count` cannot
  tell which `Seq` of `Twice` is meant, as it implements `Seq<int>` and `Seq<bool>`:
  write the generic arguments out, as in `name::<...>(...)`". Written out, as
  `count::<int, Twice>(ref twice)`, it is fine.

```
type Box<K> { int value; }
extend Box<Apple> with Named { str name(ref self) { return "apple"; } }
extend Box<Pear> with Named { str name(ref self) { return "pear"; } }
extend Box<Apple> { int weight(ref self) { return 1; } }
extend Box<Pear> { int weight(ref self) { return 2; } }
extend<K> Box<K> { int doubled(ref self) { return self.value * 2; } }
```

- An `extend` block can be written for some generic arguments of a type:
  `extend Box<Apple>`. Its functions are those of a `Box<Apple>` only. A `Box<Pear>`
  has the functions of its own block, also through a generic bound and through a
  `heap<Named>`; a `Box<Plum>` has neither: "`Box<Plum>` has no method named `name`",
  and it does not fit `T: Named`.
- Two blocks may each have a function of one name when no type is named by both:
  `Box<Apple>` and `Box<Pear>` do not meet, `Box<K>` and `Box<int>` do. Where they
  meet it is an error: "`Box<K>` already has a function named `weight`", and for an
  interface "`Box<int>` already implements `Named`".
- `Drop`, `Deepcopy`, `Zero`, `Send` and `Share` are implemented for every argument
  of a type or for none: `extend Box<Pear> with Drop` is an error that says to write
  `extend<K> Box<K> with Drop`. The compiler acts on these by the type's name.
- A function of a type's own and a function of an interface with one name is an
  error: "`Lone` already has a function named `name`". Two functions of one name
  in one block, or in two blocks of the type's own, are errors too.
- Two interfaces may each have a function of one name, and a type may implement
  both (`interface Ranked { bool less(...); }` next to `Ordered` for an `int`). A
  generic bound says which is meant: with `T: Ranked` it is the `less` of `Ranked`,
  and a `heap<Ranked>` calls that one too. Called on the type itself it is not clear
  which is meant, and that is an error: "`Twice` has a function `name` of `Named`
  and one of `Titled`, so it is not clear which is meant: call it in a generic
  function whose parameter has one of these interfaces as its bound".
  - The same holds when one of the two is a body the interface gives: with
    `interface Gather { void add(borrow self, move Self one) { ... } }` and
    `extend int with Gather {}`, `(borrow count).add(9)` on an `int` is that error,
    as `int` has `add` of `Add` too, and in a function with `T: Gather` the call is
    the body of `Gather`, never `add` of `Add`.
  - Two bounds of one parameter that each declare a function of the name leave it
    unclear as well: "`add` is a function of both `Gather` and `Combine`, the bounds
    of `T`, so it is not clear which is meant".
- A function the interface gives a body for, and the `extend` block does not write,
  is a function of the type like the others: with `interface Named { str name() {
  return "a name"; } }` and `extend Thing with Named {}`, `Thing::name()` calls it.
- A `for` loop walks a generic parameter by position when an interface of its bounds
  has `int len(ref self)` and `ref T at(ref self, copy int index)`
  (`for (T x in ref c)`), and takes values out of it when one has
  `T? next(borrow self)` (`for (T x in borrow it)`).
- A generic interface is not the type of a value: no value fits a `heap<Seq<int>>`.
  A generic parameter with the bound takes its place.
- Whether a value of a generic type is copied with its parameter follows from its
  fields. A `Handle<T>` of two numbers can be copied whatever `T` is, so a function
  that takes a `copy Handle<T>` works for a `T` that cannot be copied. A `Pair<T>` of
  two `T` is copied only where `T` can be.
- A generic argument that only a literal decides follows the type the result of the
  call is wanted as: `Box<float32> b = wrap(0.5);` makes the `T` of `wrap` a
  `float32`, and so does a result that is returned, assigned or passed on as one.
  Where nothing decides it, a decimal literal is a `float` and a whole one an `int`.
- A generic argument that nothing in the call decides follows the type the result is
  wanted as in the same way: `PriorityQueue<int, Natural<int>> q = smallest_first();`.
- A bound is checked also for a generic argument that only the result decides:
  `bool flag = number_at(ref bytes, 0);` is an error, since `number_at` needs a
  `Number` and a `bool` is not one.
- A method called on a number that is written out and has no type yet, as in
  `{255:x}`, takes it as an `int`, and a decimal one as a `float`.
- A function of an interface that takes no `self` belongs to the type, not to a
  value: `interface Number { Self zero(); }`. It is called with the type in front,
  `Money::zero()`, also on a built-in type, `int8::largest()`, `float32::epsilon()`,
  and on a generic parameter whose bound has it: with `<T: Number>`, `T::zero()` is the
  zero of whatever `T` stands for.
- `auto` is accepted for: `Deepcopy`, when every field or payload can be deep-copied;
  `Drop`; `From<E>`, on an enum with exactly one variant that carries just an `E`, which
  then wraps the error; and a user interface whose methods all have bodies.

## Modules and packages

One file is one module.

Imports:

- `import geometry::shapes;` reads `geometry/shapes.hkl`, looked up from the root of the
  package the importing file belongs to. Each file is read once. A module may have a
  file for each target instead, `geometry/shapes.linux.hkl`; see "Files for one
  target" below.
- A file sees its own declarations, the declarations of the modules it imports that it
  may use (see below), and what is built into the language. Importing is not passed
  on by itself: if `a` imports `b` and `b` imports `c`, `a` does not see `c` unless it
  imports `c` itself, or `b` says `public import c;`. Using a name from a module that
  is not imported is an error that names the `import` to add.
- `public import` passes an import on: `public import raw;` in a module gives every
  file that imports the module what `raw` declares too, as if that file imported
  `raw` itself, and what `raw` passes on in turn; a chain ends where a module comes
  round again. A library offers one import this way: when `lib.hkl` of the package
  `vulkan` says `public import raw;`, `import vulkan;` is enough to use the types of
  `vulkan::raw`. An import without a word is the file's own, and `private import` is
  an error.
- A name that is passed on is written plainly, or with the name the `public import`
  gives its module in front (`raw::VkFormat`, or the name after `as`), never with
  the name of the module that passes it on: "`Other` is declared in `more`, which
  the module `pkg` passes on: write `more::Other`, or `Other` alone". So each name
  has one module in front, the one that declares it.
- `public import raw::{VkFormat, VkExtent2D};` passes on only the listed names. An
  import that lists names may list names that the module passes on
  (`import vulkan::{Device, VkFormat};`), and takes only those.
- Passing an import on changes nothing about who may use a name: a file sees what is
  passed on to it only where it may use it (the `public` names, and those without a
  word if it is of the same package as their file). Names that meet are told apart
  as for any two imports (see below); a module that a file imports itself and that is
  passed on to it as well is one import.
- A declaration has one of three levels. Who may use it:

  ```
  private int helper() { ... }   // this file only
  int shared() { ... }            // the files of its package
  public int api() { ... }        // every file
  ```

  This applies to functions, types, enums, interfaces, aliases, constants,
  module-level variables, namespaces, methods and fields. `private` and `public` are
  reserved words. A declaration has at most one of them: `private public` is an error,
  and so is either word twice.
- Visibility does not replace imports: an import brings in the names that the
  importing file may use, and only those can be written with the module in front. The
  `public` ones always; those without a word if both files are of one package; the
  `private` ones never.
- A name that exists but cannot be used is an error that says why: "`helper` is
  private to its file: remove `private` to use it here" (from another package: "declare
  it `public`"), or "`shared` belongs to another package: declare it `public` to use it
  here".
- Names never clash between files: two files can each have functions, types,
  constants and module-level variables of the same name, whatever their level. Where
  an import brings in both, a plain use is an error; see below.
- An imported name is used directly: `area(...)`. It can also be written with the
  module's name in front: `shapes::area(...)`, `shapes::Rect`. That name is the last
  part of the import's path; the whole path, `geometry::shapes::area(...)`, is not
  another way to write it.
- Two imported modules may both have a declaration of the same name that this file may
  use. Importing both is fine; a use without a name in front is an error, and says
  which ones to choose from: `circles::area(2)`. A file's own declaration wins over
  imported ones, without a message. Helpers that two files of one package keep to
  themselves are best made `private`, so that they never meet.
- `import geometry::shapes as geo;` gives the module another name: `geo::area(...)`. The
  names are still usable directly; only the name in front changes.
- `import geometry::shapes::{area, Rect};` takes only the listed names: functions, types,
  constants, module-level variables, interfaces or namespaces. The others cannot be
  used, and the module's name cannot be put in front of the listed ones either.
- Each file is a namespace; see "Namespaces" for the rules of names with a namespace in
  front.
- A method is a declaration of its module like any other: a file reaches the
  methods of the modules it imports (also those passed on to it with `public
  import`, and also through an import that lists names, since methods are not
  listed), of its own file, and of what is built in. That holds for a method called
  on a value, a function called with a type in front (`Type::name(...)`) and a
  constructor `new Type(...)`. What another file of the program imports, or the
  program that uses a package, puts nothing in reach: with `as_ptr` of a slice
  declared in `std::memory`, `(ref data).as_ptr()` in a file that does not import
  `std::memory` is the error "the method `as_ptr` of `T[]` is declared in a module
  this file does not import: add `import std::memory;`", wherever else the program
  imports it.
- A method that implements an interface is reachable wherever the interface is: in
  a file that imports the module that declares the interface (also when it is passed
  on), and nowhere else, wherever its `extend` is. `len` of `Container` on a `List`
  needs `std::container`, which `std::list`, `std::string`, `std::map` and the other
  modules of containers pass on with `public import std::container::{Container,
  ...}`, so importing one of them is enough; a file that only receives a `List` from
  another module is told "the method `len` of `List` belongs to the interface
  `Container`, which is declared in a module this file does not import: add `import
  std::container;`".
- A type with a field that a file may not use can only be made with `new` where all its
  fields can be used: a `private` field keeps it to its own file, a field without a
  word to its own package. A constructor that the file may use works anywhere. Built
  field by field, a value names only the fields the file may use; the others are left
  out, and that only where the type says `with Zero`: "the field `h` of `Rect` belongs
  to another package: declare it `public` to use it here".
- Error messages name the file they point into.

Files for one target:

- A module may have a file for each target it is built for, with the target in the
  name of the file between the module's name and `.hkl`: `NAME.SYSTEM.hkl` or
  `NAME.SYSTEM-PROCESSOR.hkl`. The system is `windows`, `linux` or `macos`, the
  processor `x64` or `arm64`: the words that `as "name"` takes for a C name of one
  system (see "Unsafe and C interop"). A package of C bindings carries its raw layer
  this way, `raw.windows-x64.hkl`, `raw.linux-x64.hkl`, `raw.linux-arm64.hkl`,
  `raw.macos.hkl`, as `hklc bind --target` makes them (see "Binding a C library").
- `import NAME;` takes, for the target being built for (what `--target` names, or the
  machine the compiler runs on), `NAME.SYSTEM-PROCESSOR.hkl` if it is there, else
  `NAME.SYSTEM.hkl`, else `NAME.hkl`. The most specific file wins, as with the C names
  of `as`. That is so wherever a module is looked up by its name: in the program's
  own package, in a dependency (`import zlib::raw;`, and `lib.windows.hkl` for
  `import zlib;`), and below a directory (`import geometry::shapes;` takes
  `geometry/shapes.linux.hkl`).
- The module is still `NAME`: the target is no part of any name in the language. A
  file imports `raw`, writes `raw::compress`, and is told to add `import raw;`.
- A `--target` that names no processor, like `--target linux`, takes only
  `NAME.SYSTEM.hkl` and `NAME.hkl`.
- The files for other targets are not read: they are not checked when the program is
  built for one target, and may hold what is wrong for it (a header of another system
  declares other things). Each target is checked by building, or checking, for it:
  `hklc check --target aarch64-linux-gnu main.hkl`. The cache of checked units keeps
  what it found for each target apart.
- Where no file fits the target but there are files of the module for other targets,
  the import is an error that names them: "the module `raw` of the package `zlib` has
  no file for linux-arm64: there are `raw.linux-x64.hkl` and `raw.windows-x64.hkl`;
  `hklc bind --target aarch64-linux-gnu` makes one". Without any file of the module it
  is the error for a module that is not there.
- A file beside the module's whose name has another word after the module's name,
  `raw.freebsd.hkl` or `raw.linux-x86.hkl`, is an error at every `import raw;`, also
  where another file fits: it names no target, so it would be taken for none. A file
  of another module (`rawer.hkl`, `raw_extra.linux.hkl`) is no file of `raw`.
- The language server checks for the machine it runs on. `hklc doc` writes the page
  of a module from its file for the target, once.
- A file for each target is for a module that differs as a whole; a few declarations
  that differ inside one file are chosen with `when` (see "Declarations for some
  targets: `when`"). `hklc check --all-targets` checks the files of every target.
- The packages of others are built on machines their authors have not: the CI of a
  package runs `hklc check --all-targets` on its main file, or on a program that
  imports what it offers, so that every file and every branch of `when` is checked
  for every target on one machine.

Packages:

- A package is a directory with a file `hkl.toml`. The package of a file is the nearest
  directory, going up from the file, that has one. Without any, the directory of the main
  file is the package, with no dependencies.
- `hklc new <name>` makes a package in the directory `<name>` of the current
  directory, with a program that runs:

  ```
  $ hklc new app
  wrote app/hkl.toml
  wrote app/main.hkl
  wrote app/.gitignore

  next:
      cd app
      hklc run main.hkl      (build the program and run it)
      hklc import sqlite3    (add a common package, here the one for SQLite)
  ```

  - `hkl.toml` has the name and `version = "0.1.0"` under `[package]`, `main.hkl`
    prints "hello from app", and `.gitignore` names what `hklc build` makes beside the
    files: the program, what the debugger reads, and what `--keep-llvm` keeps.
    Libraries are not in it, as a package may hold those of others. The files are the
    same on every system, with `\n` at the end of each line.
  - The name of a package is that of a module: a small letter first, then small
    letters, digits and `_`, and no reserved word. `std` is not one either, as it is
    the standard library. Another name is an error.
  - The directory is made, or is there already and empty. One that has anything in it,
    hidden files too, is an error, and so is a file of that name; nothing is written
    then. The directory always has the name of the package, so there is no
    `hklc new .` for the current one.
- `hkl.toml` names the package and the packages it may import from, by path:

```
name = "app"

[dependencies]
mathlib = "../mathlib"
tools = { path = "../tools" }
```

- A path is relative to the package, unless it is absolute: `/opt/libs/vulkan`,
  `C:/libs/vulkan`.
- `import mathlib::stats;` then reads `stats.hkl` in the `mathlib` package, and
  `import mathlib;` reads its `lib.hkl`.
- `hkl.toml` also says what C code belongs to the package:

  ```
  [link]
  sources = ["native/glue.c"]     # C files compiled together with the program
  libraries = ["sqlite3"]         # libraries to link with
  search = ["libs"]               # directories where libraries are looked for
  include = ["native/include"]    # directories where the C files find their headers
  ```

  Paths are relative to the package. What the packages a program imports from ask for
  is linked too.
- `hkl.toml` may give the program an icon, under `[package]`:

  ```
  [package]
  name = "app"
  icon = "art/app.ico"
  ```

  The path is relative to the package, unless it is absolute. The file must be there
  and be an icon file of Windows (`.ico`); else `check` and a build stop with an error
  that names it. A program built for Windows carries the icon, and Explorer and the
  taskbar show it. Programs of other systems have no icon inside them: there the key
  is checked the same way and does nothing else.
- Only the package of the main file gives the program its icon; the icon of a package
  it imports from is not used, and not checked.
- `library = "static"` or `library = "dynamic"` under `[package]` makes the package a
  library that C calls, built without a `main`; see "Libraries". As for the icon,
  only the package of the main file says it.
- A package only sees its own dependencies, not those of the packages it depends on.
- Which package a file of the program belongs to follows how it is imported. The main
  file is in the main package. A module imported with a dependency's name in front is
  in that dependency's package. Any other module is in the package of the file that
  imports it. The files of the standard library, `std/builtin.hkl` included, are one
  package.
- A dependency is a directory, or a package taken with git at a version; see below.

Versions, and packages taken with git:

- `version = "MAJOR.MINOR.PATCH"` gives a package its version, where `name` may be
  written: under `[package]` or at the top. A pre-release has more after a `-`:
  `"1.0.0-rc.1"`, parts of letters, digits and `-` with dots between them. No number,
  and no part of digits, has a `0` in front of other digits. Anything else is an error
  that names the file. A program, or a package that is used as a directory, needs no
  version; a package taken with git needs one, since its tags are compared with it.
- A dependency may be taken with git, at a version:

  ```
  [dependencies]
  mathlib = "../mathlib"                                                   # a directory
  vulkan  = { git = "https://github.com/Hyper-Kepler-Language/hkl-vulkan", version = "0.2" }
  ```

  `git` is the address of the repository, `version` the versions the package works
  with. A dependency is written `"path"`, `{ path = "..." }` or
  `{ git = "...", version = "..." }`, and nothing else: another key (such as `tag`,
  `branch` or `rev`), `path` with `git`, `git` without `version` and `version`
  without `git` are errors. The commit of a version is in `hkl.lock`; code that has
  no release yet is used as a directory, from a clone.
- The address starts with `https://` or `ssh://` (`ssh://git@github.com/owner/name`;
  the form `git@github.com:owner/name` is an error that says how to write it), or with
  `file://` for a repository on this machine. `file://` reaches nothing that a
  directory could not, and lets a package be taken by version from a repository on the
  machine: a mirror, or the repositories that the tests of the compiler make.
  `http://`, `git://` and the other ways of git are errors: the first two do not make
  sure of the other end, and others start programs. An address with or without `/` or
  `.git` at its end names the same package.
- A version requirement is `MAJOR`, `MAJOR.MINOR` or `MAJOR.MINOR.PATCH`. It takes the
  versions from the one written on, up to the next one that changes its first number
  that is not 0:

  | `version =` | takes |
  |---|---|
  | `"1.2"` | 1.2.0 and later, before 2.0.0 |
  | `"1.2.3"` | 1.2.3 and later, before 2.0.0 |
  | `"1"` | 1.0.0 and later, before 2.0.0 |
  | `"0.2"` | 0.2.0 and later, before 0.3.0 |
  | `"0.2.3"` | 0.2.3 and later, before 0.3.0 |
  | `"0.0.3"` | 0.0.3 only |
  | `"0"` | 0.0.0 and later, before 1.0.0 |

  There are no other forms (`>=`, `~`, `*`, `=`, ranges): the rule gives the range, and
  `hkl.lock` the exact version. A pre-release is taken only by a requirement that names
  a pre-release, in full, of the same MAJOR.MINOR.PATCH: `"1.0.0-rc.1"` takes
  1.0.0-rc.1, 1.0.0-rc.2, 1.0.0 and the later versions before 2.0.0; `"1.0"` takes no
  pre-release.
- A release is a tag `vMAJOR.MINOR.PATCH` of the repository: `v0.2.1`, `v1.0.0-rc.1`.
  Other tags are not looked at. The `hkl.toml` at the top of the repository says the
  same version at that tag; a tag whose `hkl.toml` is missing, names no version or
  another one is an error that names the tag and what the file says.
- A package taken with git, told apart by its address, has one version in the whole
  program, however many packages ask for it: the one `hkl.lock` names while it fits all
  that ask for it, else the newest tag that fits all that ask for it. The `hkl.toml` of
  the version taken may ask for more packages; the versions are chosen again until
  nothing changes, the same way every time. Older versions are not searched for one
  that would fit better: if no tag fits all that ask, that is an error that lists who
  asks for what, and the versions there are:

  ```
  error: no version of `https://.../vec` fits all that ask for it: `app` 1.0.0 asks
  for `vec` "0.2", `geom` 1.0.0 asks for `vec` "0.1"; its tags are v0.1.0, v0.1.1, v0.2.0
  ```

  So two major versions of one package are never in one program.
- The dependencies of a package taken with git are found the same way: those it takes
  with git are part of the same choice, and its directories are below its own: a
  directory outside it (`../other`, or a path from the root) is not part of the
  repository and is an error.
- `hkl.lock`, beside the `hkl.toml` of the main file's package, keeps the version and
  the commit of every package taken with git, in the order of their addresses:

  ```
  # The version and the commit of every package of this program that is taken
  # with git. hklc writes this file; `hklc update` takes the newest versions that fit.

  [[package]]
  git = "https://github.com/Hyper-Kepler-Language/hkl-vulkan"
  version = "0.2.3"
  commit = "4f2c9b0e7d1a3c5e8f60718293a4b5c6d7e8f901"
  ```

  The commit is what is built, so a tag that is moved later changes nothing, and the
  commit is what makes sure of the files. `check`, a build, `run`, `test` and the other
  commands that read a whole program write `hkl.lock` the first time, and again when
  the packages change: a dependency added or removed, or one that asks for versions
  the lock does not have. What still fits is kept. The lock belongs in version control,
  so that everyone builds the same commits. Only the lock of the main file's package
  is read, not those of its dependencies. A lock that cannot be read is an error;
  `hklc update` writes it anew.
- `hklc update` takes the newest versions that fit for every package taken with git,
  and `hklc update <name>` for those imported as `<name>` only; both write `hkl.lock`
  and say what changed. They work on the package of the current directory.
- `hklc import <package>` adds a package taken with git to the dependencies of the
  package of the current directory (the nearest `hkl.toml`, going up, as for
  `hklc update`), fetches it and writes `hkl.lock`, so that the next build needs no
  network:

  ```
  $ hklc import sqlite3
  added sqlite3 0.1.0 (https://github.com/Hyper-Kepler-Language/common-sqlite3) to hkl.toml
  ```

  - `hklc import <name>` takes a common package: the repository
    `https://github.com/Hyper-Kepler-Language/common-<name>`. Its name is the name of
    a package, a small letter first, then small letters, digits and `_`, and it is the
    name the dependency gets. The environment variable `HKL_COMMON` names another
    place for the common packages: the name is put after it, so
    `HKL_COMMON=file:///srv/mirror/common-` takes `file:///srv/mirror/common-sqlite3`.
  - `hklc import git:<address>` takes the repository at the address, which is written
    as `git = "..."` is. The dependency gets the name that the `hkl.toml` of the
    version taken gives under `[package]`.
  - `@<requirement>` after either asks for versions, as `version = "..."` does:
    `hklc import sqlite3@0.1`, `hklc import git:https://github.com/owner/name@1.2`.
    Only an `@` after the last `/` of the address, followed by a requirement, is
    read as one, so `ssh://git@host/...` is an address. Without it, the newest release
    is taken (the newest tag `vMAJOR.MINOR.PATCH` without a pre-release), and the
    requirement written is the versions compatible with it: `"1"` for 1.4.2, `"0.3"`
    for 0.3.1, and `"0.0.3"` for 0.0.3.
  - It writes `<name> = { git = "<address>", version = "<requirement>" }` as the last
    dependency under `[dependencies]`, or under a new `[dependencies]` at the end of
    the file. The other lines stay as they are, comments too, and the new ones end as
    the file's lines do (`\r\n` or `\n`).
  - A dependency of that name that is there already is an error that says to change
    it in `hkl.toml` or run `hklc update <name>`. One taken from the same repository
    is not: with `@`, its requirement is replaced, and without, `hklc import` says it
    is there and changes nothing.
  - No `hkl.toml` in the current directory or above, a repository that cannot be
    reached (with what git said), one without versions, and no version that fits are
    errors, and so is anything that the program's packages then do not agree on, as
    for a build. After an error, `hkl.toml` and `hkl.lock` are as they were.
- The program `git` fetches a package: the tags of its repository into the cache of
  the compiler (see "The compiler"), and the commit of the version taken is checked out
  there once, as the repository has the files, with their line ends. git asks for no
  name or password: a repository it cannot reach is an error with what git said, and
  so is a `git` that cannot be started. A build whose packages are all in `hkl.lock`
  and in the cache starts no git and needs no network. A lock whose commit the
  repository no longer has is an error that names the commit and says to run
  `hklc update`.
- Nothing of a package runs when it is fetched or read: hkl has no build scripts. The
  C files of `[link] sources` are compiled as part of the build, as those of a
  directory are.
- The language server reads packages taken with git from `hkl.lock` and the cache
  only: it starts no git and writes nothing while the user types. A package that is
  not fetched yet is an error that says to run `hklc check`.

The standard library:

- `import std::text;` reads a module of the standard library. It is part of the compiler,
  so nothing needs to be installed. Its sources are in `std/`.
- There is no prelude: nothing of the library is there without an import. A program
  that prints imports `std::io`, one that uses `List` imports `std::list`, one that
  uses `String` imports `std::string`. Using one of these without its import is an
  error that names the import to add.
- The standard library is a package of its own, so a program sees only its `public`
  declarations. Its files share their other helpers among themselves.
- A file of the standard library itself, as `hklc check` and the language server get
  it, is checked as part of the standard library: as the module it is, with the other
  files of its directory as the rest of the library. A file is one of the standard
  library when its directory is the one `HKL_STD` names, or holds `builtin.hkl` and
  the file of every module of the standard library: a checkout of hkl-stdlib, or `std/`
  of hkl. A file of a program named like a module, `memory.hkl`, stays the program's.
- Only what belongs to the language itself needs no import: `Error` (behind `T!`),
  `Equal` and `Ordered` (behind `==` and `<`) with their implementations for the
  primitive types, `Drop`, `Deepcopy`, `From`, `Zero`, the methods of `str` (`len`,
  `is_empty`, `byte`), `panic`, `assert`, `size_of`, `size_for` and `slice_of`. They
  are written down in `std/builtin.hkl`, which is not a module and cannot be imported.

| Module | What it has |
|---|---|
| `std::io` | `print`, `println`, `print_int`, `print_float`, `print_char`, `flush`, `eprint`, `eprintln`; `read_line`, `read_bytes`, `input_as_bytes`, `output_as_bytes`, `set_unicode`; the interfaces `Reader` and `Writer`; `standard_input`, `standard_output`, `standard_error`, each with `is_terminal`; `BufferedReader<R>` and `BufferedWriter<W>`; see "Readers and writers" |
| `std::bytes` | `Bytes`, a buffer of bytes with a reading place, and `ByteOrder`: numbers of a fixed size written and read in either byte order; `bits_of_int`, `int_of_bits`, `bits_of_float32`, `float32_of_bits`, `bits_of_float`, `float_of_bits`; see "Readers and writers" |
| `std::container` | the interfaces of all containers: `Container`, `Sequence<T>`, `Contiguous<T>`, `Growable<T>`, `Lookup<K>`, `Associative<K, V>`, `Iterator<T>` with the steps and ends of a chain (`map`, `filter`, `enumerate`, `zip`, `take`, `skip`, `chain`, `fold`, `any`, `all`, `find`, `count`, `collect`); `smallest`, `largest`, `total`; `View<T>`, `each`, `copied`; see "Containers" |
| `std::list` | `List<T>` with `List::of([...])`; `Drain<T>`, which takes its elements out; `each()`, which looks at them |
| `std::deque` | `Deque<T>`: a queue open at both ends |
| `std::queue` | `PriorityQueue<T, O>`: a queue that hands out first what belongs first by an order; `smallest_first`, `largest_first` |
| `std::set` | `Set<T>`: elements that are each there once; `both`, `either`, `without` |
| `std::sort` | `sort`, `stable_sort`, `sort_by`, `sort_by_key`, `sort_with`, `select_nth`, `is_sorted`, `lower_bound`, `upper_bound`, `binary_search`, `reverse`; the orders `Natural`, `Descending`, `ByFunction`, `ByKey` and the interface `Order<T>`; the interface `Sortable<T>`; see "Containers" |
| `std::string` | `String` with `push_str`, `push_byte`, `push_bytes`, `push_char`, `push_int`, `push_uint`, `push_float`, `insert`, `remove`, `truncate`, `pop`, `reserve`, `as_bytes`; `String::with_capacity`, `String::from_bytes`, `String::from_bytes_lossy`; `is_utf8`; the interface `Show` behind `format` |
| `std::text` | numbers: `int_to_text`, `float_to_text`, `parse_int`, `parse_float`, and in other bases `parse_int_base`, `int_to_text_base`, `uint_to_text_base`; looking: `starts_with`, `ends_with`, `find`, `find_last`, `contains`, `occurrences`, `equal_ignoring_case`; cutting: `trim`, `trim_start`, `trim_end`, `split`, `split_on`, `lines`, `words`; building: `concat`, `join`, `replace_all`, `replace_first`, `repeat`, `pad_left`, `pad_right`, `to_upper`, `to_lower`; characters: `chars`, `char_count`, `to_utf16`, `from_utf16`, `from_utf16_lossy`; `is_digit`, `is_letter`, `is_space`; `str.to_string`, `str.as_bytes` |
| `std::fs` | whole files: `read_file`, `write_file`, `append_file`, and the same for bytes (`read_file_bytes`, `write_file_bytes`, `append_file_bytes`); `File`, a file that is open, with `SeekFrom`; `file_reader` for lines and `file_writer` (a `BufferedReader<File>` and a `BufferedWriter<File>`); `file_info`, `exists`, `is_file`, `is_dir`, `file_exists`; `copy_file`, `rename`, `remove_file`; directories: `create_dir`, `create_dir_all`, `remove_dir`, `remove_dir_all`, `list_dir`, `list_entries`, `walk_dir`, `current_dir`, `set_current_dir`, `temp_dir`; paths as text: `path_join`, `path_parent`, `path_name`, `path_stem`, `path_extension`, `path_with_extension`, `path_is_absolute`, `path_normalize`, `path_parts`; see "Files" |
| `std::env` | `args`, `env_var`, `set_env_var`, `remove_env_var`, `env_vars`, `program_path` |
| `std::process` | `exit`, `run`; `Command`, `Process`, `Stream`, `ProcessInput`, `ProcessOutput`; `capture` and `Finished`; see "Programs that are started" |
| `std::math` | the interfaces `Number`, `Signed`, `Whole` and `Real`; `min`, `max`, `clamp`, `abs`, `sign`, `pow_whole`; for whole numbers `gcd`, `lcm`, `modulo`, `checked_add`/`sub`/`mul`, `saturating_add`/`sub`/`mul`; for `float32` and `float` alike `sqrt`, `pow`, `hypot`, `exp`, `log`, `log2`, `log10`, `floor`, `ceil`, `round`, `trunc`, `fract`, `sin`, `cos`, `tan`, `asin`, `acos`, `atan`, `atan2` (angles in radians), `to_radians`, `to_degrees`, `lerp`, `smoothstep`, `is_nan`, `is_finite`; `pi`, `tau`, `euler`; see "Numbers and space" |
| `std::bits` | the bits of every whole-number type: `test_bit`, `set_bit`, `clear_bit`, `toggle_bit`, `assign_bit`; `mask`, `mask_below`, `mask_from`; fields: `field`, `signed_field`, `with_field`, `with_field_wrapping`, `fits_field` and `Field`; `count_ones`, `count_zeros`, `leading_zeros`, `trailing_zeros`, `leading_ones`, `trailing_ones`, `lowest_bit`, `highest_bit`, `parity`; `shift_left`, `shift_right`, `shift_right_signed`, `rotate_left`, `rotate_right`, `reverse_bits`, `byte_swap`, `is_little_endian`, `to_big_endian`, `from_big_endian`, `to_little_endian`, `from_little_endian`; `is_power_of_two`, `next_power_of_two`, `previous_power_of_two`, `log2_floor`, `log2_ceil`, `align_up`, `align_down`, `is_aligned`; `has_all`, `has_any`, `with_flags`, `without_flags`; `BitSet`; see "Bits" |
| `std::time` | `now_ms`, `now_ns`, `cpu_ms`, `steady_us`, `pause`, `pause_for`; `Duration`, `Instant`, `Stopwatch`; `DateTime` with `DateTime::parse`, `Weekday`, `days_from_date`, `date_from_days`, `weekday_of_days`, `is_leap_year`, `days_in_month`, `local_offset`; see "Time" |
| `std::map` | `Map<K, V>` with `insert`, `remove`, `swap_remove`, `contains`, `map[key]`, `get`, `find`, `get_or_insert`, `index_of`, `clear`, `len`, `is_empty`, `key_at`, `value_at`, `entries`, `keys`, `values`, `each`, `drain`; the interface `Hash`, implemented for the whole numbers, `float32`, `float`, `char`, `bool`, `str` and `String`, for tuples, arrays, slices and `T?` of those, and written by `auto` for a type of your own; `hash_combine` |
| `std::sync` | `Atomic`, `AtomicBool`, `Lock<T>`, `ReadWriteLock<T>`, `Once<T>`, `Channel<T>` with `Sender<T>` and `Receiver<T>`, `Shared<T>` and `Weak<T>`, `cancelled`; see "Concurrency" and "Values with several owners" |
| `std::memory` | `Checked<T>`; `Arena`, memory handed out piece after piece and given back at once; `Pool<T>` and `Handle<T>`, values side by side under names that know when their value is gone; memory as bytes: `zeroed`, `bytes_of`, `number_at`, `until_zero`, `copy_into`, `copy_within`, `fill`, `compare_bytes`, `address_of`, `align_of`, and on slices `as_ptr`, `as_bytes`, `as_mut_bytes`, `as_slice_of`, `as_mut_slice_of`; see "Values with several owners", "Arenas and pools" and "Memory as bytes" |
| `std::simd` | `Vector<T, lanes>`, `load`/`store`, lane-wise compare and select, `sum`, `dot`, `mul_add_into` and other whole-slice helpers; see "Vectors" |
| `std::json` | `JsonValue`; `json_parse` and `json_try_parse` read a text; `json_get`, `json_item`, `json_path`, `json_len`, `json_text`, `json_int`, `json_float`, `json_bool` look into a value, and give a null value, "", 0 or false for what is not there; `json_object`, `json_array`, `json_of_...`, `json_set`, `json_push` build one; `json_to_text` writes it; the interface `Json` with `json_encode` and `json_decode`, written by `auto` for a type of your own, the annotation `@json` and `JsonReadError`; see "JSON" |
| `std::variants` | the interface `Variants`, written by `auto` for an enum whose variants carry nothing: `variants`, `variant_named`, `variant_name`; see "The variants of an enum" |
| `std::linear` | what geometry asks of a `Vector` (`dot`, `length`, `normalize`, `cross`, `distance`, `lerp`, `reflect`, `angle_to`), `vector2`, `vector3`, `vector4`, `point3`; `Matrix<T, size>` with `identity`, `transform`, `transpose`, `determinant`, `inverse`, `*`, `+`, `-`; `translation`, `scaling`, `rotation`, `rotation_x`, `rotation_y`, `rotation_z`, `look_at`, `perspective`, `orthographic`; `Quaternion<T>`; see "Numbers and space" |
| `std::random` | `Random`: a generator with a seed; `pick`, `shuffle`, `system_seed`; see "Random numbers" |
| `std::net` | `IpAddress` and `Address` (a machine, and a machine with a port), `lookup` (the addresses of a name); `Listener` and `Connection` (TCP); `Datagram` and `Packet` (UDP); `Waiter` and `Ready` (which of many sockets can go on); see "The network" |
| `std::test` | `check`, `check_equal`, `check_differs`, `check_works`, `check_fails`, `check_some`, `check_none`, `fail`; see "Tests" |
| `std::library` | `Library`, a dynamic library that is open, with `Library::open`, `find_function` and `find_data`; `LibraryError`; `library_file_name`; see "Libraries" |
- `List<T>` has `push`, `pop`, `insert`, `remove`, `swap_remove`, `swap`, `truncate`,
  `append`, `retain`, `first`, `last`, `contains`, `index_of`, `clear`, `reserve`,
  `capacity`, `len`, `is_empty`, `list[i]`, `list[a..b]`, `as_slice`, `as_mut_slice`,
  `drain`, `sort` and `stable_sort` (for an ordered `T`), and `sort_by`,
  `stable_sort_by` and `reverse` (from `Sortable`). `List::with_capacity(n)` makes
  one with room for `n` elements. An empty list has no memory yet.
- `List::of([1, 2, 3])` makes a list of the values written out in an array, in their
  order, with room for just them; the generic argument follows from the values or
  from where the list goes (`List<uint8> bytes = List::of([7, 8]);`). The array is
  moved in, so a variable that owns something is written with `move` in it, as in
  any array: `List::of([move first, move second])`. An array written out does not
  become a list by itself, as a text written out does not become a `String`: that
  would take memory where nothing says so. `List::of` is the word that says it, as
  `new String("...")` is for text.
- `String` has `push_str`, `push_byte`, `push_bytes`, `push_char`, `insert`, `remove`,
  `truncate`, `pop`, `clear`, `reserve`, `len`, `is_empty`, `as_str`, `as_bytes`, `==`
  and `<`.
  Text is UTF-8; `len` and positions count bytes, `chars` gives characters. See "Text".
- A `Map` keeps its entries in the order they were added. A loop walks them:
  `for (Entry<K, V> entry in ref map) { ... entry.key ... entry.value ... }`.
  `key_at(i)` and `value_at(i)` give single ones. `map[key]` stops the program if
  the key is missing; `get` and `find` do not.
- Indexing a type calls its `at` method with whatever `at` takes: a whole number for a
  list, a key by reference for a map. A `for` loop counts through the places of a type
  whose `at` takes a whole number. A type whose `at` takes something else, or that has
  none, is walked through what its method `entries()` gives, if it has one that takes
  nothing and gives a reference to something a loop can count through: this is how a
  map is walked, and a type of your own that keeps its elements in a list. A loop
  whose variable has another type than the entries is one error: "expected `int`,
  found `Entry<int, int>`".
- `set_env_var(name, value)` (`std::env`) gives a variable of the environment a value,
  for this program and for the programs it starts from then on; `remove_env_var(name)`
  takes one out. An empty value is a value: the variable stays set, to nothing. A
  name that is empty or has `=` in it fails with `Error::InvalidArgument`. `set_env_var` and `remove_env_var` are `unsafe`: the
  environment belongs to the whole program, and the C library reads it without a lock,
  also inside other functions of C, so changing it while another task runs is
  undefined. A program sets its variables in `unsafe`, before it starts tasks.
  `env_vars()` gives every variable with its value as a `Map<String, String>`.
  `program_path()` is the path of the file of the running program, where `args()[0]`
  is the word it was started with. Names, values, arguments and paths are UTF-8 in the
  program on every system: on Windows `std::env`, `std::fs`, `std::process` and
  `program_args()` hand them to the system and take them from it as UTF-16, through
  the functions of Windows that take that, and not in the code page of the system.
  Text for a console and from one goes the same way (see "Readers and writers").
- All of it is written in hkl, the runtime included. There is no C code in the
  compiler or in a program: where something needs the operating system, it calls the
  C library (`malloc`, `putchar`, `fopen`, ...) through `extern "C"`.

## Declarations for some targets: `when`

What differs between systems inside one file is chosen with `when`, in the syntax of
the language, while the file is read. There is no preprocessor.

```hkl
// declarations per system, at the top of a file
when windows {
    public type Handle = ptr<uint8>;
} else {
    public type Handle = int32;
}

// a type that differs per system
public type Key = when windows { int32 } else { uint32 };

// a field only some systems have
public type Window {
    public int32 width;
    when windows {
        public ptr<uint8> hwnd;
    }
}

// functions of C for one system
extern "C" {
    when windows {
        uint32 current_process_id() as "GetCurrentProcessId";
    } else {
        int32 getpid();
    }
}
```

- The condition is made of the target words that `as "name"` takes and the names of
  the files of a module say: the systems `windows`, `linux` and `macos`, and the
  processors `x64` and `arm64`, joined with `and`, `or`, `not` and parentheses:
  `when linux and not arm64`, `when (windows or macos) and x64`. `not` binds tightest,
  then `and`, then `or`. A system word holds when the program is built for that
  system, a processor word when it is built for that processor. The target is what
  `--target` names, or the machine the compiler runs on; a `--target` that names no
  processor, like `--target linux`, makes both `x64` and `arm64` false.
- A word that is no target word is an error that names them: "`freebsd` names no
  target that hkl knows: a condition of `when` takes `windows`, `linux`, `macos`,
  `x64` and `arm64`, with `and`, `or`, `not` and parentheses". `&&`, `||` and `!` are
  the operators of values, not of conditions of `when`, and are an error there that
  says so; so are two words without `and` or `or` between them.
- The grammar, where a branch holds what may stand where the `when` stands:

  ```
  when      = "when" condition "{" branch "}" { "else" "when" condition "{" branch "}" } [ "else" "{" branch "}" ]
  condition = all { "or" all }
  all       = single { "and" single }
  single    = "not" single | "(" condition ")" | "windows" | "linux" | "macos" | "x64" | "arm64"
  ```

- Where `when` stands:
  - at the top of a file, and in a namespace, around declarations of every kind: types,
    enums, interfaces, `extend` blocks, functions, constants, module-level variables,
    `extern` blocks and namespaces. At the top of a file also around `import`: a
    module that only some systems have is imported in their branch. In a namespace an
    `import` is an error there as everywhere else in it;
  - in the body of a type, around fields;
  - in an `extern` block, around functions and variables of C;
  - in place of a type, wherever a type is written: `when windows { int32 } else {
    uint32 }`. Each branch holds one type, and `else` is always there, so that the
    type names one for every target: without it, "a type chosen with `when` has
    `else`, so that it names a type for every target".
- `when` around declarations needs no `else`: where no condition holds, none of the
  branches is there. `else when` goes on with another condition; the first branch
  whose condition holds is taken, and no other of the same `when`.
- `public`, `private` and `unsafe` are written on each declaration inside a branch,
  not in front of `when`, and `public` and `private` on each field.
- Not around statements in a body: there, what is done on one system only is chosen
  with `if on_windows()` or `if on_macos()` (see "Unsafe and C interop"), whose side
  that does not hold is not generated. Unlike a branch of `when`, the other side of
  such an `if` is checked like any code, so names in it exist on every target. A
  `when` that stands as a statement is an error that says this. In a body `when`
  chooses only a type: `when windows { int32 } else { int64 } handle = 0;`.
- Not around the methods of an `extend` block or an interface, or the variants of an
  enum: the whole declaration goes under `when`.
- At the top of a file, in a type and in an `extern` block, `when` in front of a type
  with a name after it is that type: `when windows { int32 } else { int64 } counter =
  0;` is a module-level variable. A `when` that holds declarations is told apart by
  what is in its braces.
- A branch that is not taken for the target is read, so its syntax errors are
  reported on every machine, and then left out: its names are not looked up, its
  types not checked, and it may name what this target does not have, a function of
  another system's C library or a module of its own. It is not checked when the
  program is built or checked for this target; `hklc check --all-targets` checks
  every target (see "The compiler").
- The same name declared in two `when` whose conditions both hold for a target (`when
  windows` and `when x64` on windows-x64) is declared twice for that target: the error
  of any name declared twice, reported where both are there.
- What the program is then is what the taken branches hold, as if the others were not
  written: `hklc tree` shows the taken ones, `hklc doc` documents them, and the cache
  of checked units keeps what it found for each target apart.
- Which one to write, so that each thing has one spelling:
  - a function of C that every system has, with the same parameters and for the
    same work, but under another name on some, is one declaration with `as "name"
    windows "name"` (see "Unsafe and C interop"): `as "write" windows "_write"`;
  - a function of C that only some systems have is declared in a branch of `when`
    in the `extern` block, and so is every function of hkl that calls it, in the same
    branch at the top of the file. A public function is declared once, outside of
    `when`, and calls a private one that each branch declares;
  - a number that differs between systems (an error code, a flag, a place in a
    structure of C) is a constant that each branch declares;
  - what a body does differently on one system, with only what every system
    declares, is `if on_windows()` or `if on_macos()`.
- `when` or files for one target (see "Modules and packages"): a whole module that
  differs between targets, like the raw layer of C bindings that `hklc bind --target`
  writes for each, is a file per target, `raw.linux-x64.hkl`. A few declarations,
  fields or functions of C that differ inside a module are written with `when`, in
  the one file.

## Containers

```
import std::container;
import std::list;
import std::sort;

int total<C: Sequence<int>>(ref C numbers) {
    mut int sum = 0;
    for (int x in ref numbers) {
        sum += x;
    }
    return sum;
}

mut List<int> scores = new List<int>();
(borrow scores).push(42);
sort(borrow (borrow scores).as_mut_slice());
(borrow names).sort_by(shorter);
for (String name in (borrow names).drain()) { ... }
```

Every container of the standard library is built on interfaces of `std::container`,
one on top of the other:

| Interface | What it has | Who has it |
|---|---|---|
| `Container` | `len`, `is_empty` | all of them, and `String` |
| `Sequence<T>: Container` | `at`: `xs[i]`, and `for` loops that walk the elements in order | `List`, `Deque`, `Set` |
| `Contiguous<T>: Sequence<T>` | `as_slice`, `as_mut_slice`: the elements side by side in memory | `List` |
| `Growable<T>: Container` | `push`, `pop`, `clear`, `reserve` | `List`, `Deque` |
| `Lookup<K>: Container` | `contains` | `Map`, `Set` |
| `Associative<K, V>: Lookup<K>` | `at`: `map[key]`, `insert`, `remove`, `clear` | `Map` |
| `Iterator<T>` | `next`: hands out values one by one, for `for` loops; the steps and ends of a chain | the drains, `each()`, `keys()`, `values()`, every step |

- Code that works on any container asks for the interface:
  `int total<C: Sequence<int>>(ref C numbers)` takes a list, a deque or a set of
  numbers. It is generated once for every type it is used with, so nothing is looked
  up while it runs. A `for` loop walks a `C: Sequence<T>` by its places, and takes
  the values of an `I: Iterator<T>` one by one.
- A type of your own that implements these interfaces works with all of it.
- An iterator hands out values that belong to whoever takes them. `drain` takes every
  element out of a `List`, `Deque`, `Set` or `Map`, in order, and leaves it empty:
  `for (T value in (borrow list).drain())`. What the loop does not take is released.
  `(borrow list).drain().collect()` takes all into a list; `.count()` counts them.
- A slice is the fastest way to walk elements, and what sorting and searching work
  on: `(ref list).as_slice()` to read them, `(borrow list).as_mut_slice()` to change
  them in their places. Nothing can be added or taken away through a slice.
- A `Deque<T>` takes and gives elements at both ends, each in the same short time:
  `push_front`, `push_back`, `pop_front`, `pop_back`, `front`, `back`, `deque[i]`
  counted from the front.
- A `Set<T>` holds each element once: `insert` says whether it was new, `remove`
  whether it was there, `contains`, and `set[i]` and `for` loops walk the elements
  in the order they were added. An element of a set is also its key, so it cannot be
  changed in its place: `numbers[0] = 2` and `borrow numbers[0]` are errors. The same
  holds for every type that finds its elements by what they are (it is `Lookup` but
  not `Associative`). It is a `Map` underneath.
- A `Map<K, V>` keeps its entries side by side, in the order they were added. A table
  of slots finds them; each slot holds the place of an entry and half of its key's
  hash, so that most keys that do not match are told apart without looking at the
  entry. `map[key]` looks once. `remove` keeps the order of the others;
  `swap_remove` is quicker and puts the last entry in the place of the one taken out.
  `index_of(key)` gives the place of an entry, or -1.
- A `String`, `List`, `Map`, `Set`, `Deque` or `Bytes` that is not given is empty:
  `List<int> items; (borrow items).push(1);` (see "Zero").

Chains of iterators:

```
int sum = (borrow numbers).drain()
    .filter(function bool(ref int n) { return n % 2 == 0; })
    .map(function int(move int n) { return n * n; })
    .fold(0, function int(move int sum, move int n) { return sum + n; });

int long_names = (ref names).each()
    .filter(function bool(ref View<String> name) { return (ref name.value).len() > 5; })
    .count();
```

- An `Iterator<T>` is also the start of a chain. A step takes the iterator and gives
  a new one; an end takes it and gives a result. They are methods that every
  iterator has, written once in the interface.
- The steps: `map(step)` changes every value, `filter(keep)` keeps the values of
  which `keep` says true, `enumerate()` hands out `(number, value)` counted from 0,
  `zip(other)` hands out pairs until one of the two ends, `take(n)` stops after `n`
  values, `skip(n)` leaves the first `n` out, `chain(after)` goes on with a second
  iterator.
- The ends: `fold(start, step)` makes one result from all values, `any(test)` and
  `all(test)` stop as soon as the answer is known, `find(test)` gives the first value
  that fits as a `T?`, `count()` counts, `collect()` gives a list.
- `smallest(source)`, `largest(source)` and `total(source)` are functions, because
  they need `<` or `+` of the values: they give a `T?`, `none` for no values.
- Nothing is allocated for a chain and nothing runs before an end asks for values.
  Each step is a type of its own that holds the iterator before it, so the compiler
  makes one loop of the whole chain, with the functions put in line. The types are
  named after the steps (`Mapped`, `Filtered`, `Enumerated`, `Zipped`, `Taken`,
  `Skipped`, `Chained`); a program names them only where it keeps a chain in a
  variable.
- A function in a chain may capture variables, like any closure. The chain then ends
  in the function it is written in.
- A value goes through the chain as its owner: `map` is handed each value with
  `move`, `filter`, `any`, `all` and `find` look at it with `ref`. What no end takes
  is released.
- A container hands out its elements in two ways. `drain()` takes them out and hands
  them over. `each()` leaves them where they are and hands out a `View<T>` of each:
  `view.value` is the element, to read. `List`, `Deque`, `Set` and `Map` have `each()`
  (a map hands out views of its entries); a map also has `keys()` and `values()`;
  `each(slice)` walks a slice, and `SequenceEach<C, T>::over(ref c)` any sequence of
  your own.
- `copied(source)` turns views into the values themselves, for values that can be
  copied: `total(copied((ref numbers).each()))`.

Maps, more:

- `get(key)` gives a copy of the value as a `V?`, for values that can be copied:
  `none` for a key that is not there. `find(key)` gives a `View<V>?` for a value of
  any type: the value stays in the map.
- `get_or_insert(key, value)` gives a `borrow` of the value under `key`, and stores
  `value` there first if the key is new. It looks the key up once:
  `(borrow counts).get_or_insert(copy word, 0) += 1;`.
- `map[key] = value`, `map[key] += 1` and `map[key].field = x` change the value of a
  key that is there, where it is. The value is worked out before the key is looked up.
- A key is looked up as the type the map has: a `Map<String, V>` is asked with a
  `String`. A map whose keys are texts that outlive it can be a `Map<str, V>`.

Keys of your own:

```
type Cell { int x; int y; }
extend Cell with Hash auto;

mut Map<Cell, Tile> tiles = new Map<Cell, Tile>();
```

- `extend T with Hash auto;` makes the hash of a `type` from the hashes of its
  fields, in their order, and that of an enum from the name of the variant and what
  it carries. This fits the `==` a type has by itself, which compares part by part.
  A type with an `==` of its own writes `hash` itself, with `hash_combine(a, b)` to
  make one hash of two: equal keys must have the same hash.
- `float` and `float32` are keys by their value: `0.0` and `-0.0` are one key. A value
  that is not a number equals nothing, so it is never found again.
- Whole numbers are spread with the finishing step of splitmix64, texts with FNV-1a,
  and two hashes are made into one by turning the first, multiplying it with a large
  odd number, mixing the second in and spreading the result the same way.
- `Hash` is also there for tuples of two to four parts, arrays and slices, and `T?`,
  when their parts have it, so a `(int, int)` can be a key.

Sets, more: `both(other)`, `either(other)` and `without(other)` make a new set of the
elements that are in both, in either, or only in the first. The elements are copied,
so they are of a type that can be deep-copied.

Priority queues (`std::queue`):

```
mut PriorityQueue<int, Natural<int>> next = smallest_first();
(borrow next).push(5);
(borrow next).push(2);
int? first = (borrow next).pop();          // 2

mut PriorityQueue<Step, ByKey<Step, int>> open =
    new PriorityQueue<Step, ByKey<Step, int>>(new ByKey<Step, int>(cost_of));
```

- A `PriorityQueue<T, O>` hands out first what belongs first by its order `O`, an
  `Order<T>` of `std::sort`. `smallest_first()` and `largest_first()` make queues by
  `<`; `new PriorityQueue<T, O>(order)` takes any order, and
  `PriorityQueue<T, O>::from_list(list, order)` makes one of a whole list in a number
  of steps that grows with its length only.
- `push(value)` and `pop()` (a `T?`) take about as many steps as the number of
  elements has binary digits; `peek()` looks at the first without taking it and
  stops the program if there is none. `len`, `is_empty`, `clear`, `reserve`.
- `drain()` hands the elements out in order for a `for` loop or a chain, and leaves
  in the queue what is not taken: `(borrow queue).drain().take(3).collect()`.
  `into_sorted()` uses the queue up and gives all of it as a list.
- It is a binary heap in a `List`. Of elements that belong before neither, any one
  may come first. The code is made once for every order, so `<` is compared directly.

Sorting and searching (`std::sort`):

- `sort(borrow xs)` sorts in the order of `<`. It is an introsort: it divides around
  the median of three elements, sorts small parts by insertion, and switches to heap
  sort for a part that was divided too often, so it never takes more than about
  n log n steps. Equal elements may change places.
- `stable_sort(borrow xs)` keeps equal elements in the order they had: it sorts short
  runs by insertion and merges them. It needs room for a copy of the elements while
  it works.
- `sort_by(borrow xs, less)` sorts with a function: `less(a, b)` says whether `a`
  belongs before `b`. `sort_by_key(borrow xs, key)` sorts by a key that can be
  ordered.
- `select_nth(borrow xs, n)` puts the element that belongs at place `n` there, smaller
  ones before it and larger ones after it: quicker than sorting when one place
  matters, like the median.
- `is_sorted`, `lower_bound`, `upper_bound` and `binary_search` work on sorted
  elements; `binary_search` gives a place as an `int?`. `reverse` turns the order
  round.
- How elements are ordered is an `Order<T>`: a type with
  `bool less(ref self, ref T first, ref T second)`. `Natural<T>` is the order of `<`,
  `Descending<T>` the other way round, `ByFunction<T>` and `ByKey<T, K>` hold a
  function. Every function above has a form that takes one, ending in `_with`:
  `sort_with(borrow xs, new Descending<int>())`. A type of your own that implements
  `Order<T>` works as well. The code is generated once for every order, so the
  natural order compares directly, without a call.
- `Sortable<T>: Contiguous<T>` is the interface of a container that can be sorted
  where it is. It gives `sort_by`, `stable_sort_by` and `reverse` as methods, written
  once in the interface; a container that implements it has them:
  `extend<T> List<T> with Sortable<T> { }`.

## Values with several owners

```
import std::sync;
import std::memory;

type Node {
    String name;
    Checked<List<Shared<Node>>> children;    // a node owns its children
    Checked<Weak<Node>?> parent;             // and looks back at its parent
}

Shared<Node> root = new Shared<Node>(...);
Shared<Node> also = (ref root).share();      // one more owner of the same node
Weak<Node> back = (ref root).weak();         // looks at it without owning it

(ref (ref root).get().children).change(function void(borrow List<Shared<Node>> list) with (ref child) {
    (borrow list).push((ref child).share());
});

switch by (ref back).share() {
    some owner => { println(ref (ref owner).get().name); }
    none => { println("the node is gone"); }
}
```

A value has one owner, and that is enough for most programs. Where a value is
reached from several places that all keep it, like the objects of a game that their
manager, their parent and the code of the game all hold, these types are for it.

- A `Shared<T>` (`std::sync`) is a value on the heap with several owners. `share()`
  gives one more owner, and the value is released when the last owner dies. `get()`
  is a `ref` to the value: the owners read it. `owners()` says how many there are,
  and `same(ref other)` whether two own the very same value.
- A `Weak<T>` (`std::sync`) looks at the value of a `Shared` without owning it, so it
  does not keep the value there. `(ref shared).weak()` makes one, `another()` one
  more. `share()` gives an owner, as a `Shared<T>?`: `none` if the last owner is
  gone. `alive()` says whether there still is an owner, `watches(ref shared)` whether
  it looks at the value that `shared` owns. Two values that own each other are never
  released; the way back from a part to its whole is a `Weak`.
- A `Checked<T>` (`std::memory`) is a value that can be changed through a `ref`, which
  is all that the owners of a `Shared` have. `read(work)` lets the function `work`
  read the value, `change(work)` lets it change the value. The rule that a value is
  changed from one place at a time still holds: it is checked while the program runs,
  and a `change` of a value that is being read or changed stops the program, as does
  a `read` of one that is being changed. `in_use()` asks beforehand. `swap` and `set`
  put a new value in, and `get()` gives a deep copy.
- One task has all of a `Checked`; it cannot be shared between tasks. What tasks
  change together goes into a `Lock`.
- Counting the owners costs next to nothing while only one task runs: the counts of
  `Shared` and `Weak`, and the count of what is allocated, are kept the plain way
  while no other task runs, and as a whole (like an `Atomic`) while one does. A
  program that runs an `invoke for` now and then counts the plain way again once its
  parts are done.
  The built-in `count_add`, `count_load` and `count_claim` do this, for types that
  keep such a count themselves; they are `unsafe`, as they write through a pointer.
  A thread that C code starts on its own is not known to hkl: what it calls must not
  touch a `Shared` of the program.
- A `Cell<T>` holds a value that can be copied, like a number: `get()` gives a copy
  and `set` puts a new value in, without any check, because nothing can refer into
  it. It is the type everything above is built on.
- What a `Cell` holds refers to nothing: no reference, slice, `str`, function value
  or value of an interface, and no type that holds one, also behind a `ptr` (a
  `List<str>`, a `Shared<str>`). What is in a cell is changed through a `ref`, where
  the borrow checker does not follow it, so a view put there could outlive what it
  views, through another owner of the cell as well. `new Cell<str>(...)` is the error
  "the constructor of `Cell` puts its `T` in a `Cell`, but a `str` refers to memory it
  does not own: ...". Generic code that puts its `T` in a cell (`Checked<T>`, a type
  of the program with a `Cell<T>` field) passes the rule on to its `T`, and it is
  checked where the code is used with a real type, as the copy rule is.

## Arenas and pools

```
import std::memory;

mut Arena frame = new Arena(65536);
borrow Particle spark = (ref frame).put(new Particle(0.0, 1.0));
float32[] weights = (ref frame).slice(64, 0.0);
// ... the work of one frame ...
(borrow frame).reset();                       // everything is given back at once

mut Pool<Ship> fleet = new Pool<Ship>();
Handle<Ship> flag = (borrow fleet).insert(new Ship(...));
fleet[flag].hull -= 10;
(borrow fleet).remove(copy flag);
(ref fleet).contains(copy flag);              // false: the handle knows
```

Most values are an allocation of their own, or a place in a list. These two types
(`std::memory`) are for the other cases.

- An `Arena` hands out memory piece after piece, each right behind the last, and
  gives it all back at once: with `reset`, or when the arena dies. Handing out a
  piece takes a few instructions. It takes its memory from the system in blocks of
  the size given to `new Arena(bytes)`; `reset` keeps the largest block, so an arena
  that is reset every frame soon asks the system for nothing.
- `put(value)` puts a value into the arena and gives a `borrow` of it. `slice(count,
  value)` gives `count` places side by side that all hold `value`. `text(content)`
  gives a copy of a text. `used_bytes()` says how much was handed out.
- What an arena hands out refers to the arena. While any of it is in use, the arena
  cannot be reset, moved or released: "`arena` cannot be borrowed for changing: `a`
  still refers to it". Nothing has to be freed and nothing can be used too late.
- An arena holds values that own nothing and refer to nothing: numbers, and types
  made of them. Nothing in it is released one by one, and what a value refers to is
  not known to live as long as the arena. Both are checked where `put` and `slice`
  are called: "`put` keeps its `T` after the call, but a `str` refers to memory it
  does not own, which may be gone by then". What refers: a `ref`, a `borrow`, a
  slice, a `str`, a function value, a value of an interface, and a type with one of
  those in it; a `ptr` is a number here. One task has all of an arena.
- A `Pool<T>` keeps values of one type side by side. `insert(value)` gives a
  `Handle<T>`, `pool[handle]` is the value, `remove(handle)` takes it out as a `T?`,
  and `contains(handle)` says whether it is still there. `handles()` lists the handles
  of all values, `clear()` takes all out, and `len` and `is_empty` are those of every
  container.
- A handle is two numbers. It can be copied and kept anywhere, also inside the values
  of the pool, because it owns nothing and borrows nothing. The place of a value that
  was taken out is used again, and a handle to the old value still finds it gone.
  `pool[handle]` of a value that is gone stops the program; `Handle<T>::nothing()` is
  a handle that names no value.
- This is how values refer to each other without owning each other, where a `Weak`
  would need each value to be a `Shared` of its own.
- `List`, `Map` and `String` take their memory from the system; a program does not
  choose another allocator for them.

## Memory as bytes

```
import std::list;
import std::memory;

VkLayerProperties empty = zeroed();                     // every byte zero, C's `= {0}`
mut List<VkLayerProperties> found = List<VkLayerProperties>::filled(count, zeroed());
// ... C fills `(ref found).as_ptr()` and says how many it wrote ...
(borrow found).truncate(written);

uint8[] mapped = unsafe { slice_of::<uint8>(copy pointer, size); };
List<uint8> pixels = List<uint8>::from_bytes(ref mapped);
List<uint32> code = List<uint32>::from_bytes((ref shader).as_bytes());
uint32[]? words = (ref bytes).as_slice_of();         // none if not aligned
uint32 magic = number_at(ref bytes, 0);              // at any place
uint8[] raw = bytes_of(ref header);
String name = String::from_bytes(until_zero(ref properties.layerName))?;
copy_into(borrow target[0..4], ref source);
fill(borrow items, zeroed());
```

These are for code that works with C and with memory as bytes. All of it is safe to
call: what each reads or writes is inside a slice, and is checked.

- Memory that C hands over is made a slice with the built-in
  `slice_of::<T>(pointer, count)`. Making one needs an `unsafe` block: nothing can
  check that `pointer` points at `count` elements, or that they stay there while the
  slice is in use. Using the slice needs none; its index is checked. It is held in a
  `mut` variable to be changed through.
- `zeroed()` is the zero of its type, made as a value to hand on, as to `filled` or
  `fill`: every byte zero, what a structure of C is before C fills it. It is declared
  `zeroed<T: Zero>()`, and a type is a `Zero` in a bound when it has a zero (see
  "Zero"). So it refuses what a value left out refuses, with the same reason: a
  `heap<T>`, a function value, a `T!`, an enum without a variant numbered 0, a type
  with its own constructor outside its `extend` unless it says `with Zero`. It also
  needs a type that can be copied. A generic function that calls it says `T: Zero`.
  A variable or a field that is simply not given is zero without it.
- `List<T>::filled(count, value)` is a list of `count` copies of `value`. With
  `zeroed()` it is room for C to fill: C is handed `as_ptr()`, and `truncate` makes
  the list as long as what C wrote.
- `bytes_of(ref value)` is the bytes a value is kept in, as a `uint8[]` to read, and
  `(ref items).as_bytes()` those of the elements of a slice. Both are for types that
  are numbers side by side: every byte is written when a value is made, and every
  pattern of bytes is a value. That is a number, a `ptr`, a C function as a value, an
  enum with numbers whose variants carry nothing, and arrays, tuples and `type`s of
  those with no room between the parts or after them, that own nothing (no `drop`)
  and whose fields the code may use. Not a `bool` or a `char`, a `str` or a slice, a
  `T?`, an enum whose variants carry values or have no numbers, nor a `Vector` whose
  lanes are not a power of two. The compiler checks it where they are called:
  "`bytes_of` hands out every byte of its `T`, but a `Gap` is not numbers side by
  side: ...". A `type Gap { uint8 small; uint64 large; }` has seven bytes of room; put
  the large fields first, name the room as a field (`uint8[7] unused;`), or pack it
  (`type Gap pack 1 { ... }`, see "How a type is laid out"), as a header of a file is.
- The same rule holds for `compare_bytes`, `as_mut_bytes`, `as_slice_of`,
  `as_mut_slice_of`, `number_at` and `List<T>::from_bytes`: a type of the program that
  says `with Number` is a number for arithmetic, but these take it only when it is
  numbers side by side.
- `number_at(ref bytes, at)` is the number whose bytes start at `at`, in the byte order
  of this machine (`std::bits` turns it round). `at` may be any place, also one where
  the number could not be in memory. A number that goes past the end stops the
  program, as an index does.
- `(ref items).as_slice_of()` sees a slice of numbers as numbers of another type in
  the same memory: `uint32[]? words = (ref bytes).as_slice_of();`. It is `none` unless
  the bytes are a whole number of the new numbers and start at an address that one
  can be at. `List<T>::from_bytes(ref bytes)` copies them into a list instead, from
  anywhere; bytes that are not a whole number of `T`s stop the program.
  `as_mut_bytes()` and `as_mut_slice_of()` are the same views to change. Only numbers
  are seen as other numbers or written as bytes, because every pattern of bytes is a
  number; a `bool` is not.
- `copy_into(borrow target, ref source)` copies the elements of one slice into another
  of the same length, `copy_within(borrow items, from, to, count)` inside one slice.
  The two parts may overlap. `fill(borrow items, value)` sets every element;
  `fill(borrow items, zeroed())` makes every byte zero. These work for elements that
  can be copied. Lengths that differ, or parts that are not inside the slice, stop the
  program.
- `compare_bytes(ref first, ref second)` compares two slices byte by byte, as C's
  `memcmp`: below 0, 0 or above 0. Of two where one starts with the other, the shorter
  comes first. For numbers of more than one byte this is not the order of the numbers.
- `until_zero(ref bytes)` is the bytes before the first zero byte: the text in an array
  of C, `char name[256]`. `String::from_bytes` makes a `String` of it.
- `address_of(ref value)` is where a value is, as a number; `align_of::<T>()` is the
  alignment of a `T` (1, 2, 4, 8 or 16), worked out when the program is compiled.
  `(ref items).as_ptr()` is where the elements of a slice start, for a function of C,
  as `as_ptr()` of a `List` is; it is a null pointer for an empty slice.

## Vectors

```
import std::simd;

Vector<float32, 4> a = [1.0, 2.0, 3.0, 4.0] as Vector<float32, 4>;
Vector<float32, 4> b = a * a + a;        // every lane at once
b[0] = 0.5;                              // one lane
float32[4] back = b as float32[4];
```

A `Vector<T, lanes>` (`std::simd`) is a fixed number of values of one type, its lanes,
that the processor works on all at once. The compiler keeps it in the vector registers
(SSE and AVX on x64, NEON on arm64).

- The lanes are whole numbers, `float32`, `float64` or `bool`. There are 1, 2, 4, 8, 16,
  32 or 64 of them, written as a number or a constant: `Vector<float32, width>`. Any of
  these works on every processor; where the processor has no instruction that wide,
  the work is split into smaller steps.
- A vector is made from an array of the same length with `as`, and turned back into
  one the same way: `[1, 2, 3, 4] as Vector<int32, 4>`, `v as int32[4]`. The values
  of the array must fit the lanes without `as`.
- `v[i]` reads or sets one lane. The index is checked: a constant while compiling, any
  other while the program runs, which stops it with exit code 101 when out of range.
  A range does not take a part of a vector: turn it into an array first.
- `+`, `-`, `*`, `/` and `%` work lane by lane on two vectors of the same type with
  number lanes, and so does `-` in front of one. Whole-number lanes follow the rules
  of single numbers: a lane that does not fit its type stops the program, and
  `--release` leaves that check out; a lane divided by zero, the smallest number
  divided by -1, and a lane shifted by less than 0 places or by its width or more stop
  the program in every build.
- `&`, `|`, `^`, `<<`, `>>` and `~` work lane by lane on whole-number lanes. On `bool`
  lanes, `&`, `|`, `^` and `!` combine masks lane by lane.
- `as` from one vector to another with the same number of lanes converts every lane
  as `as` converts one value: `ints as Vector<float32, 4>`.
- `==` and `!=` compare whole vectors: `a == b` is true when every lane is equal. `<`,
  `>`, `<=` and `>=` do not compare vectors.
- A vector can be copied, has no owner to release, and can be a field, a list
  element or a generic argument. Generic code takes it as
  `Vector<T, lanes>` with `<T: Add, const int lanes>`; arithmetic on lanes of a
  generic type needs the same bounds as on single values.
- Its size is that of its lanes: a `Vector<float32, 4>` takes 16 bytes, and a `bool`
  lane takes one byte. It is aligned as one lane, so it may be wherever a lane may be:
  at any element of a slice of its lanes, and in memory from `malloc`. In a `type`
  after a `uint8`, a `Vector<float32, 4>` starts at byte 4, and every lane is where a
  `float32` needs to be, so a `ref` or `borrow` may point at one. In a packed type a
  lane may be anywhere, and is read and set with `=` where it is, like a field there.

`std::simd` also has the pieces that loops over many numbers are made of, and helpers
that work on whole slices with them:

```
float32 total = sum((ref speeds).as_slice());
mul_add_into((borrow xs).as_mut_slice(), (ref vxs).as_slice(), copy dt);   // xs[i] += vxs[i] * dt
Vector<float32, 8> eight = load::<float32, 8>(ref (ref xs).as_slice(), 16);
```

- `load::<T, lanes>(ref items, at)` gives the `lanes` elements from `at` on as one
  vector, and `store(borrow items, at, v)` puts them back. Both check once that all
  the lanes are in the slice, and stop the program if not.
- `splat::<T, lanes>(x)` has `x` in every lane. `less_lanes`, `greater_lanes` and
  `equal_lanes` compare two vectors lane by lane and give a `Vector<bool, lanes>`;
  `select(mask, yes, no)` takes each lane from `yes` where the mask is true, else from
  `no`. `lane_min` and `lane_max` are the smaller and larger lane of two vectors;
  `any_lane` and `all_lanes` look at a mask.
- `lane_sum`, `lane_smallest` and `lane_largest` bring the lanes of one vector to one
  number.
- On whole slices: `sum` and `dot` (for a `T: Number`), `min_of` and `max_of` (`none`
  for an empty slice); `scale` and `clamp_all` change every element; `add_into`,
  `sub_into`, `mul_into` and `mul_add_into` change the elements of one slice by those
  of another of the same length, and stop the program if the lengths differ. Setting
  every element is `fill` of `std::memory`.
- The helpers take `slice_lanes` (8) elements at a time and the few left over one by
  one, so a slice of any length works. Their arithmetic is the same as a loop over the
  elements, except that `sum` and `dot` add the lanes in another order: with `float`
  elements, the last bits of the result can differ from adding one after another.
  That order is also what makes them faster than a plain loop, which the compiler may
  not reorder.

## Numbers and space

```
import std::math;
import std::simd;
import std::linear;

float32 side = sqrt(x * x + y * y);            // worked out in float32
float angle = atan2(1.0, 1.0);                 // and this in float

T area<T: Real>(copy T radius) {               // for both
    return T::from_float(pi) * radius * radius;
}

Vector<float32, 4> ahead = vector3::<float32>(0.0, 0.0, -1.0);
Matrix<float32, 4> place = translation(vector3::<float32>(10.0, 0.0, 0.0)) * rotation_y(0.5);
Vector<float32, 4> moved = (ref place).transform(point3::<float32>(1.0, 2.0, 3.0));
Quaternion<float32> turn = Quaternion<float32>::from_axis_angle(copy ahead, 0.25);
```

Numbers (`std::math`):

- A function of `std::math` works for every type it makes sense for, without a cast:
  `sqrt(x)` is worked out in `float32` for a `float32` and in `float` for a `float`.
  A decimal number written out is a `float` unless something says otherwise.
- Three interfaces say what a number type has, and generic code asks for them.
  `Number` is every number type: `T::zero()`, `T::one()`, `T::largest()`,
  `T::smallest()`, `T::from_int(n)`, `T::from_float(x)` and `to_float()`. `Signed` is
  the ones with negative values. `Real` is `float32` and `float`, with
  `T::epsilon()` and what the functions below need.
- `T::function()` calls a function of an interface that takes no `self`, on a type
  or on a generic parameter: `int8::largest()`, `T::zero()`.
- `min`, `max` and `clamp` work on everything that has an order. `abs` and `sign`
  work on every signed number, `pow_whole(base, n)` on every number with a whole
  exponent that is not negative.
- For an `int`: `gcd`, `lcm` and `modulo` (never negative, where `%` keeps the sign of
  the left side). What every whole-number type has for results that do not fit is
  described below; what it has for its bits, powers of two among them, is in "Bits".
- For a `Real`: `sqrt`, `pow`, `hypot`, `exp`, `log`, `log2`, `log10`; `floor`, `ceil`,
  `round` (halves go away from zero), `trunc`, `fract`; `sin`, `cos`, `tan`, `asin`,
  `acos`, `atan`, `atan2(up, along)`, with angles in radians; `to_radians`,
  `to_degrees`; `lerp(from, to, t)` and `smoothstep(low, high, value)`; `is_nan`,
  `is_finite`.
- `pi`, `tau` and `euler` are `float` constants. A `float32` takes one with `as`,
  generic code with `T::from_float(pi)`.

Space (`std::linear`):

- The vector is the `Vector<T, lanes>` of `std::simd`. `std::linear` gives it methods
  for `T: Real`: `dot`, `length`, `length_squared`, `normalize`, `distance`,
  `lerp`, `reflect`, `angle_to` and `cross`. `normalize` of a vector of length 0
  gives a vector of zeros.
- A vector has 1, 2, 4, 8, ... lanes. A place or direction in space is one of four
  lanes: `vector3(x, y, z)` has 0 in the last, as a direction has, and
  `point3(x, y, z)` has 1 there, so that a matrix that moves things moves it.
  `vector2` and `vector4` make the others. `cross` uses the first three lanes.
- A `Matrix<T, size>` is `size` rows by `size` columns, for the vectors of `size`
  lanes: 2 or 4. `Matrix<float32, 4>::identity()` changes nothing;
  `transform(vector)` changes a vector; `a * b` does `b` first and then `a`.
  `transpose`, `determinant` and `inverse` are there for every size; `inverse` gives
  `none` for a matrix that flattens everything. `a + b` and `a - b` on two matrices
  of the same size add and subtract number by number. `get(row, column)` and `set`
  reach one number, and `columns[c][r]` is the same number.
- The changes of space are matrices of 4: `translation(by)`, `scaling(factors)`,
  `rotation(axis, angle)`, `rotation_x`, `rotation_y`, `rotation_z`,
  `look_at(eye, target, up)`, `perspective(fov_y, aspect, near, far)` and
  `orthographic(left, right, bottom, top, near, far)`.
- The axes are right-handed: with x to the right and y up, z points at the viewer,
  and a positive angle turns counter-clockwise seen from where the axis points.
  A view looks along its own -z. `perspective` and `orthographic` put what is seen
  into the cube from -1 to 1 on every axis, depth too, as OpenGL and raylib want it.
- A `Quaternion<T>` is a turn in space as four numbers, `x`, `y`, `z` and `w`.
  `identity()`, `from_axis_angle(axis, angle)` and `from_euler(x, y, z)` (about the
  x axis first, then y, then z) make one. `a * b` does `b` first. `rotate(vector)`
  turns a vector, `to_matrix()` gives the same turn as a matrix, `to_euler()` the
  three angles. `conjugate`, `inverse`, `normalize`, `length`, `dot`. `slerp(to, t)`
  goes from one turn to another at an even speed, `nlerp` straight through and a
  little quicker.

### Whole numbers that do not fit

```
import std::math;

uint8 level = 250;
uint8 wrapped = wrapping_add(copy level, 10);      // 4
uint8? fits = checked_add(copy level, 10);         // none
uint8 full = saturating_add(copy level, 10);       // 255
```

- `a + b` on whole numbers stops the program when the result does not fit its type.
  Where that is expected, one of three functions says what happens instead, for every
  whole-number type and for `add`, `sub` and `mul`: `wrapping_add` gives the low bits
  of the result (it is built in and needs no import), `checked_add` gives a `T?` that
  is `none` if the result does not fit, and `saturating_add` gives the largest or
  smallest value of the type in that case.
- `Whole` is the interface of the whole-number types: `Number`, and `T::bit_count()`,
  `T::has_sign()`, `to_bits()` (the bits of a value as a `uint64`) and
  `T::from_bits(bits)`. `std::bits` is written with them.

### Bits

```
import std::bits;

uint8 flags = set_bit(0, 3);                      // 8
bool on = test_bit(copy flags, 3);                // true
int ones = count_ones(0b1011_0000 as uint8);      // 3
uint32 turned = byte_swap(0x12345678 as uint32);  // 0x78563412
int? top = highest_bit(copy flags);               // 3; none for 0
uint64 place = align_up(1000 as uint64, 256);     // 1024

// C: struct { uint32_t index : 24; uint32_t kind : 8; }
Field index = new Field(0, 24);
Field kind = (ref index).next(8);
mut uint32 word = (ref index).set(0, 70000);
word = (ref kind).set(copy word, 255);
uint32 which = (ref index).get(copy word);       // 70000

mut BitSet seen = new BitSet();
(borrow seen).insert(130);
```

- `std::bits` works on every whole-number type, `T: Whole`. A value is looked at as
  the bits it is kept in, as many as its type has. Places are counted from the lowest
  bit, place 0. A negative number has its highest bit set.
- One bit: `test_bit(value, place)`, and `set_bit`, `clear_bit`, `toggle_bit` and
  `assign_bit(value, place, on)`, which give the changed value. A place the type has
  not stops the program.
- Masks: `mask::<T>(start, width)` has `width` bits set from `start` up;
  `mask_below::<T>(place)` every bit below `place`, `mask_from::<T>(place)` the bit at
  `place` and all above.
- Fields: `field(value, start, width)` reads the bits of a field as a number,
  `signed_field` reads them as a number with a sign. `with_field(value, start, width,
  part)` gives the value with `part` in the field and stops the program if `part` does
  not fit; `with_field_wrapping` keeps only the low bits of `part`, which is how a
  negative number goes in. `fits_field(part, width)` asks first.
- hkl has no bit fields in a `type`. Where C packs small numbers into one, the `type`
  holds the one number, and a `Field` names each part once: `new Field(start, width)`,
  or `(ref before).next(width)` for the field right above another. `get`,
  `get_signed`, `set`, `set_wrapping` and `mask` are the functions above for that
  field; `end()` is the place right above it. Packing several fields is setting one
  after the other.
- Counting: `count_ones`, `count_zeros`, `leading_zeros`, `trailing_zeros` (both give
  the whole width for 0), `leading_ones`, `trailing_ones`, and `parity` (whether the
  count of ones is odd). `lowest_bit` and `highest_bit` give the place of the lowest
  or highest 1 as an `int?`, `none` for 0.
- Moving: `value << n` stops the program for an `n` below 0 or not below the width of
  the type. `shift_left(value, n)` and `shift_right(value, n)` are defined for every
  `n`: what is moved out is gone, the width or more leaves 0, and a negative `n` moves
  the other way. `shift_right` brings in zeros also for a negative number;
  `shift_right_signed` brings in copies of the highest bit, as `>>` does on a type
  with a sign. `rotate_left` and `rotate_right` take any count. `reverse_bits` turns
  the order of the bits round, `byte_swap` that of the bytes.
- Byte orders: `is_little_endian()` says whether this machine keeps the lowest byte
  first. `to_big_endian` and `from_big_endian` turn a number between the order of
  this machine and the highest byte first, as networks send it; `to_little_endian`
  and `from_little_endian` the same for the lowest byte first.
- Powers of two: `is_power_of_two`, `next_power_of_two` (1 for 0 and below; stops the
  program if none fits the type), `previous_power_of_two`, `log2_floor` and
  `log2_ceil` (these three stop the program for 0 and below). `align_up(value,
  alignment)` and `align_down` round to a multiple of a power of two, `is_aligned`
  asks whether a value is one; an alignment that is not a power of two stops the
  program.
- Flags kept in one number: `has_all(flags, wanted)`, `has_any`, `with_flags(flags,
  added)` and `without_flags(flags, removed)`.
- A `BitSet` is a set of whole numbers from 0 up, one bit for each, that grows to hold
  the largest one: `insert`, `remove` and `contains` (each says whether something
  changed or was there), `smallest` and `largest` (`none` when empty), `clear`,
  `len`, `is_empty`, `==`, and `both`, `either` and `without`, as a `Set` has them.
  `each()` hands out its numbers, the smallest first. A negative number cannot be put
  in; `contains` says no to one.
- An optimised build makes one instruction of `count_ones`, `leading_zeros`,
  `trailing_zeros`, `rotate_left`, `rotate_right` and `byte_swap` where the processor
  has one. `count_ones` and `leading_zeros` need a processor newer than the first x64
  ones for that (`popcnt`, `lzcnt`); for those, the code is a few instructions without a
  loop.

## Random numbers

```
import std::random;

mut Random random = new Random(42);              // the same numbers in every run
int die = (borrow random).next_int(1, 7);        // 1 to 6
float part = (borrow random).next_float();       // from 0 up to 1
if (borrow random).chance(0.25) { ... }          // one time in four
shuffle(borrow random, (borrow cards).as_mut_slice());
int card = pick(borrow random, (ref cards).as_slice());

mut Random other = Random::from_system()?;       // other numbers in every run
```

A `Random` (`std::random`) is a generator of random numbers with a seed.

- The same seed gives the same numbers on every system and in every build. A game
  can replay a run, and a test can name the seed that broke it.
- `new Random(seed)` takes any `uint64`. `Random::from_system()` takes the seed from
  the system (`system_seed()`), and fails with `Error::Unsupported` where the system
  gives none.
- `next()` gives 64 random bits. `next_int(low, high)` gives a whole number from `low`
  up to, but not including, `high`, like the range `low..high`; `next_index(count)`
  one from 0 up to `count`. Each number is as likely as the others. An empty range
  stops the program.
- `next_float()` gives a `float` from 0 up to, but not including, 1, and
  `next_float32()` a `float32`. `next_float_in(low, high)` and
  `next_float32_in(low, high)` give one between two numbers.
- `next_bool()` is true half of the time, `chance(probability)` as often as asked.
- `next_normal(mean, deviation)` gives a number of the bell curve. It uses the
  logarithm of the C library, so its last bits can differ between systems. Everything
  else is the same everywhere.
- `pick(borrow random, ref items)` gives one element of a slice, and
  `shuffle(borrow random, borrow items)` puts a slice in a random order. `fill(borrow
  bytes)` fills a slice with random bytes.
- `split()` gives a second generator whose numbers have nothing to do with those of
  the first: one for each task, or for each part of a game. The same seed and the
  same splits give the same generators.
- A `Random` is plain data. It can be copied, stored in a type and sent to a task. A
  copy gives the same numbers as the one it was copied from.
- There is no generator that is simply there. A `mut` module-level variable exists
  once for every task and starts with its declared value, so every task would get
  the same numbers; and a hidden seed from the system would make no run like another.
  A program makes its generator and passes it on.
- The generator is xoshiro256\*\* by Blackman and Vigna, seeded through splitmix64.
  It is fast and good for games, simulations and tests. It is not for secrets: who
  sees a few numbers can work out the rest.

## Time

```
import std::time;

Instant start = Instant::now();
work();
Duration taken = (ref start).elapsed();
println(ref format "that took {taken}");          // that took 0.0152s

mut Stopwatch frames = Stopwatch::start();
while running {
    float dt = (ref (borrow frames).lap()).as_seconds();
    update(copy dt);
    pause_for(Duration::milliseconds(2))?;
}

DateTime now = DateTime::now_utc();
println(ref format "{now}");                      // 2026-12-10T17:53:08.25Z
```

There are two clocks. The time of day says when something is, and jumps when the
clock of the machine is set. The clock that only goes forward says how long something
took.

- A `Duration` is a length of time, counted in nanoseconds. It is made with
  `Duration::seconds(n)`, `milliseconds`, `microseconds`, `nanoseconds`, or
  `seconds_float(0.25)`. `+`, `-`, `<` and `==` work on it, and it can be negative.
  `as_seconds()` gives a `float`; `whole_seconds()`, `whole_milliseconds()`,
  `whole_microseconds()` and `whole_nanoseconds()` give whole numbers. `times(n)` and
  `scaled(factor)` make it longer or shorter. It is written in seconds: `1.5s`.
- An `Instant` is a moment on the clock that only goes forward. `Instant::now()` reads
  it, `elapsed()` says how long ago that was, `since(ref earlier)` what two are apart,
  and `after(time)` gives a later one. Instants are compared with `<`. A later one is
  never before an earlier one.
- A `Stopwatch` measures from `Stopwatch::start()`. `elapsed()` is the time since
  then. `lap()` is the time since the last lap, which is the time of a frame when it
  is called once a frame. `restart()` begins anew.
- `pause_for(time)` waits for a `Duration`, never shorter and as exactly as the
  system allows. The last part of the wait is spent looking at the clock: 16
  milliseconds on Windows, 2 elsewhere. `pause(milliseconds)` is the plain wait. Both
  come back with `Error::Cancelled` when the task is asked to stop.
- `now_ms()` and `now_ns()` are the time of day, counted from the start of 1970.
  `steady_us()` is the clock that only goes forward, in microseconds. `cpu_ms()` is the
  processor time the program has used.
- A `DateTime` is a moment as a date and a time of day: `year`, `month` (1 to 12),
  `day`, `hour`, `minute`, `second`, `nanosecond`, and `offset`, the seconds its clock
  is ahead of UTC. The fields can be read and set; `is_valid()` says whether they name
  a moment that exists.
- `DateTime::from_unix(seconds)` makes one in UTC from the seconds since 1970, and
  `to_unix()` gives the seconds back. Both work before 1970 too. They are written in
  hkl, with whole numbers, and are the same on every system.
- `DateTime::now_utc()` is now. `DateTime::now_local()` is now on the clock where the
  machine stands; `local_offset(seconds)` asks the system how far that clock is ahead
  of UTC at a moment, summer time included. `at_offset(seconds)` writes the same
  moment for another clock.
- `weekday()` gives a `Weekday` (`Weekday::Monday` to `Weekday::Sunday`), and
  `day_of_year()` the day in its year. `after(time)` and `since(ref earlier)` work as
  for an `Instant`.
- A `DateTime` is written the way ISO 8601 says: `2038-01-19T03:14:08Z`, or
  `2024-06-01T14:30:00+02:00` for a clock ahead of UTC.
- `DateTime::parse(ref text)` reads what a `DateTime` is written as and gives a
  `DateTime?`: `none` for text that is not a date, or a date that does not exist. The
  time may be left out (midnight), may follow a `T` or a space, and may leave out its
  seconds; the clock is `Z`, `+02:00` or `-0500`, and UTC if nothing is written.
- `days_from_date(year, month, day)` and `date_from_days(days)` count days from the
  1st of January 1970. `is_leap_year(year)` and `days_in_month(year, month)` say what
  a year and a month hold. The calendar is the one in use today, also for years
  before it was made. There are no leap seconds.
- These, the methods of `Duration` and those of `DateTime` that read no clock are
  `compile`: a constant may call them (see "Compile-time functions").

## Files

```
import std::fs;

String text = read_file("notes.txt")?;
write_file_bytes("save.bin", (ref bytes).as_slice())?;

mut File file = File::edit("save.bin")?;
(borrow file).seek(16, SeekFrom::Start)?;
int got = (borrow file).read(borrow header)?;
(borrow file).close()?;

for (String line in file_reader("notes.txt")?) {
    println(ref line);
}

create_dir_all("saves/slot1")?;
String path = path_join("saves/slot1", "world.dat");
```

`std::fs` reads and writes files, as a whole or in pieces, works with directories, and
takes paths apart.

- Every call that can fail gives a `T!` with a built-in `Error`: `NotFound` when there
  is nothing at the path, `PermissionDenied`, `AlreadyExists`, `InvalidArgument` for a
  name the system does not take, and `Io` for everything else. The older `remove_file`,
  `set_current_dir`, `file_exists` and `is_dir` say `true` or `false`.
- Bytes are never changed on the way. Every file is opened the binary way, on Windows
  too, so what is written is what is read back.
- A path is a text, a `str` or a `String`. There is no type of its own for it: a path
  goes to and comes from everything else in the library as it is.

Whole files:

- `read_file(path)` gives the content as a `String`, `read_file_bytes(path)` as a
  `List<uint8>`.
- `write_file(path, text)` and `write_file_bytes(path, bytes)` make the file or
  replace what was in it. `append_file` and `append_file_bytes` add to its end, and
  make the file if it is missing.
- `copy_file(from, to)` copies the content. `rename(from, to)` gives a file or a
  directory another name, or moves it; a file that has the new name is replaced.

A file that is open:

- A `File` is read and written at one place, which moves on with every byte.
  `File::open(path)` reads a file that is there. `File::create(path)` makes a file, or
  empties the one that is there, and can write and read it. `File::append(path)`
  writes at the end. `File::edit(path)` reads and writes a file that is there and keeps
  its content; `File::edit_or_create(path)` makes it if it is missing.
- `read(borrow bytes)` fills a slice and says how many bytes it read: fewer only at the
  end of the file, 0 when nothing is left. `read_exact` fails with `InvalidData` if the
  file ends first. `read_all()` gives the rest of the file.
- `write(ref bytes)` and `write_text(ref text)` write everything they are given.
- `seek(offset, from)` moves the place and gives the new one, counted from the start.
  `from` is `SeekFrom::Start`, `SeekFrom::Current` or `SeekFrom::End`. `position()` is
  the place, `size()` the length of the file.
- `flush()` hands what was written on to the system.
- The file is closed when the value dies. `close()` closes it earlier and says whether
  everything arrived. A closed file fails with `InvalidArgument`.
- A `File` can be handed to another task.

Lines and many small writes:

- A `File` is a `Reader` and a `Writer` of `std::io` (see "Readers and writers").
  `file_reader(path)` opens a file behind a `BufferedReader`, which hands out its
  lines; `file_writer(path)` makes one behind a `BufferedWriter`, which collects small
  writes into large ones. `write_line(text)` writes the text and `\n`, on every
  system. `flush()` of the writer says whether what was written arrived; what is
  still collected is written when the writer dies.
- A file that ends with an end of line has no empty line after it.

What a path is:

- `file_info(path)` gives a `FileInfo`: its `kind` (`FileKind::File`, `Directory`,
  `Link` or `Other`), its `size` in bytes, and `changed`, the time of the last change in
  seconds since the start of 1970. A link is followed.
- `exists(path)` says whether there is anything, `is_file` whether it is a file,
  `is_dir` whether it is a directory.

Directories:

- `create_dir(path)` makes one directory; `create_dir_all(path)` also makes the ones
  on the way, and is fine with what is there already.
- `remove_dir(path)` removes an empty directory, `remove_dir_all(path)` one with
  everything in it. A link in it is removed, not what it leads to.
- `list_dir(path)` gives the names in a directory, `list_entries(path)` the names with
  what each is, as `DirectoryEntry` values. Both are sorted by name, byte by byte, so
  the order is the same on every system.
- `walk_dir(path)` gives everything below a directory. Each name is the path from the
  directory on, with `/` between its parts. A directory comes right before what is in
  it. Links are listed and not followed.
- `current_dir()` and `set_current_dir(path)` are the directory that names without one
  are looked up in. `temp_dir()` is the directory of the system for files that are not
  kept.

Paths as text. These only look at the text, never at the disk:

- The separator is `/`. On Windows `\` is one as well, and a path can start with a
  drive (`C:\`). On the other systems `\` is a letter like any other.
- `path_join(a, b)` puts `b` inside `a`, with a `/` where one is needed. If `b` is
  absolute the result is `b`.
- `path_name` is the last name, `path_parent` the path without it. `path_stem` is the
  last name without its extension and `path_extension` the extension without the dot:
  `notes` and `txt` for `a/notes.txt`. A dot at the very start of a name, as in
  `.config`, starts no extension. These four give views of the path.
- `path_with_extension(path, "md")` changes the extension; an empty one takes it away.
- `path_is_absolute(path)` says whether a path starts at a root.
- `path_normalize(path)` leaves out `.`, takes `name/..` away, and writes one `/`
  between the names. `path_parts(path)` gives the root, if there is one, and the names.

## Readers and writers

```
import std::io;
import std::bytes;

void! copy_lines<R: Reader, W: Writer>(move R from, borrow W to) {
    for (String line in new BufferedReader<R>(move from)) {
        (borrow to).write_line(ref line)?;
    }
    return;
}

mut Output out = standard_output();
copy_lines(File::open("notes.txt")?, borrow out)?;

mut Bytes packet = new Bytes();
(borrow packet).write_uint16(513, ByteOrder::Big);
(borrow packet).write_text("hello")?;
uint16 kind = (borrow packet).read_uint16(ByteOrder::Big)?;
```

Everything that bytes are read from is a `Reader`, and everything they are written
to is a `Writer` (`std::io`): a `File`, a `Connection`, the input and the outputs of
the program, the pipes of a program that was started, and a `Bytes` in memory.

- A `Reader` has `read(borrow into)`: it puts bytes into a slice and says how many,
  at least one if there are any, and 0 when no more will come. Written once for every
  reader: `read_exact(borrow into)` fills the slice or fails with
  `Error::InvalidData`, `read_all()` gives everything that is left as a
  `List<uint8>`, and `read_text()` gives it as a `String`.
- What a `read` that the program writes says it read is checked where the library
  builds on it (`read_exact`, `read_all`, `read_text`, a `BufferedReader`): a number
  below 0 or above the room it was given stops the program: "a `Reader` said it read
  100000 bytes into room for 4096".
- A `Writer` has `write(ref data)`, which writes all of the data, and `flush()`,
  which hands on what is held back on the way (nothing, for most of them). Written
  once for every writer: `write_text(text)` and `write_line(text)`, which adds `\n`.
- Code that works on any of them asks for the interface. As a generic parameter,
  `<R: Reader>`, it is compiled for each type and calls directly; as a value,
  `borrow Reader` or `heap<Reader>`, it is compiled once and looks the method up
  while it runs. The library's own types take the first way.
- `standard_input()`, `standard_output()` and `standard_error()` give the input and
  the two outputs of the program as values. The input hands out each byte once,
  whether through the reader, `read_line` or `read_bytes`; what is written to the
  output goes the same way as what `print` writes, in order.
- `is_terminal(ref self)` of each of the three says whether it is a terminal, where a
  person types or reads (a console on Windows), rather than a file, a pipe or `NUL`:
  `(ref standard_output()).is_terminal()` tells whether colors belong in the output.
- A console shows text as Unicode on every system. A console of Windows takes bytes in
  a code page of its own, which is seldom UTF-8, so there what a program writes to a
  console (the output and the error output, whoever writes: `print`, `eprint`, the
  writers, the message of a `panic` or of an error while the program runs) is handed
  over as UTF-16, and what is typed into a console is read as UTF-16 and arrives as
  UTF-8. `set_unicode(false)` (`std::io`) turns that off for the whole program, and
  `set_unicode(true)` on again: with it off, the bytes go to the console and come from
  it as they are, in its code page. What was printed before the call goes out the way
  it was set until then. The code page of the console is never changed, as it is not
  the program's alone and would stay changed after it.
  - Only a console is meant. An output that is a file or a pipe gets the bytes as they
    are, whatever the setting is. On Linux and macOS a console takes UTF-8 and the
    setting changes nothing.
  - A character may be written in parts, byte by byte too: each of the two outputs
    keeps the start of a character and shows it when its last byte is written.
  - Bytes that are not UTF-8 are shown as U+FFFD on the console, one for the longest
    start of a character there is, and so is a character that is not complete when the
    program ends.
  - The ends of lines are the same with the setting on and off (see `output_as_bytes`
    and `input_as_bytes`), and so is Ctrl+Z, which ends the input at the start of a
    line.
- A `BufferedReader<R>` owns a reader, reads from it in large pieces, and hands out
  lines: `read_line()` gives the next one as a `String?`, and a `for` loop walks all
  of them. A line ends with `\n` or `\r\n`; the end is not part of the line. The last
  line needs no end. `none` also ends the lines when reading fails; `failed()` tells
  the two apart. It is a `Reader` itself. `source()` is the reader underneath.
- A `BufferedWriter<W>` owns a writer and collects what is written into large
  pieces. It is a `Writer`: `flush()` hands everything on and says whether that
  worked. What is still collected is written when it dies. `target()` is the writer
  underneath.
- A `Bytes` (`std::bytes`) is a buffer that grows as it is written to, with a place
  that reading goes on from (`position`, `seek`, `remaining`). `write_uint16(value,
  order)` and the same for `uint8`, `uint32`, `uint64`, `int8` to `int64`, `float32`
  and `float64` add a number at the end, in the order of bytes that `ByteOrder` names:
  `Little`, the lowest byte first, or `Big`. `read_uint16(order)` and its like give
  the next number, or fail with `Error::InvalidData` if too few bytes are left; the
  place then stays where it was. `uint16_at(at, order)` reads at any place, and
  `set_uint16(at, value, order)` writes over bytes that are there, for a length that
  is only known once what follows it is written. `read_slice(count)` and
  `read_string(count)` take the next bytes as they are; `as_slice()`, `unread()` and
  `take()` give the bytes.
- A method that only reads its receiver fits a method that the interface declares
  with `borrow self`. A `Connection` reads and writes through `ref self`, since what
  changes is with the system, and is a `Reader` and a `Writer` all the same: one task
  can read it while another writes.

## Programs that are started

```
import std::process;

Finished found = capture("git", ["status", "--short"])?;
println(ref format "git said {(ref found.output).len()} bytes and ended with {found.code}");

mut Command sort = new Command("sort");
(borrow sort).input(Stream::Pipe);
(borrow sort).output(Stream::Pipe);
mut Process process = (ref sort).start()?;
mut ProcessInput to = (borrow process).take_input()?;
(borrow to).write_line("pear")?;
(borrow to).write_line("apple")?;
(borrow to).close();
mut ProcessOutput from = (borrow process).take_output()?;
String sorted = (borrow from).read_text()?;
int code = (borrow process).join()?;
```

- `run(command)` hands a command line to the shell of the system and gives the exit
  code. A `Command` starts a program directly: `new Command(program)`, then
  `argument(text)` for each argument. An argument reaches the program exactly as it
  is given, whatever blanks, quotes or backslashes it holds; no shell reads it.
- The program is looked for in the directories of `PATH`, unless its name has a
  directory in it. `directory(path)` is where it starts instead of where this program
  is, and `variable(name, value)` a variable of the environment that it gets besides
  those of this program.
- `input`, `output` and `error` say where each stream of the program leads:
  `Stream::Inherit` (that of this program, which is what a command starts with),
  `Stream::Discard` (nowhere), or `Stream::Pipe` (to this program).
- `start()` gives a `Process`, or fails with `Error::NotFound` if there is no such
  program or directory, and `Error::PermissionDenied` if it may not be run.
- `take_input()`, `take_output()` and `take_error()` give the ends of the pipes, each
  once: a `ProcessInput` is a `Writer`, a `ProcessOutput` a `Reader`. Closing the
  input (`close()`, or letting it die) tells the program that no more comes; reading
  gives 0 when the program has closed its end. Writing to a program that no longer
  reads fails with `Error::Closed`.
- `join()` waits until the program has ended and gives its exit code; a program that
  a signal ended has 128 plus the signal. `kill()` ends it by force. A program that
  is not joined runs on by itself.
- A program that writes more than a pipe holds waits until it is read. Whoever pipes
  both the output and the error output reads one of them in a task of its own, or the
  two programs wait for each other.
- `capture(program, arguments)` starts a program, waits for it, and gives a
  `Finished` with its exit code and everything it wrote to its output. Its input is
  empty and its error output that of this program.
- On Windows the program is started with `CreateProcess`, and the arguments are
  quoted the way programs there take their command line apart. Elsewhere this
  program is doubled (`fork`) and the copy becomes the new program (`execv`, or
  `execve` when the command gives variables of the environment). Everything the copy
  needs is made before the `fork`: the arguments, the environment, and the places
  along `PATH` where the program may be. The copy then only calls what C allows at any
  moment in a program with threads (`dup2`, `close`, `chdir`, `execve`, `_exit`, ...),
  and asks for no memory.

## The network

```
import std::net;

Listener listener = new Listener(8080)?;                      // every address of this machine
for (Connection connection in borrow listener) {
    invoke handle(move connection) in connections;            // a task for each
}

Connection connection = new Connection(ref Address::loopback(8080))?;
(ref connection).write_text("hello")?;
(ref connection).end_writing()?;
String answer = (ref connection).read_text()?;

Datagram socket = new Datagram(ref Address::any(0))?;
(ref socket).send_to((ref bytes).as_slice(), ref Address::parse("10.0.0.7:9000")?)?;
```

`std::net` has connections (TCP) and datagrams (UDP), for IPv4 and IPv6.

- An `IpAddress` is a machine: `IpAddress::parse("10.0.0.1")`, `IpAddress::v4(10, 0, 0, 1)`,
  `IpAddress::v6(bytes)`, `loopback()`, `any()`, `broadcast()`, and `loopback6()` and
  `any6()` for IPv6. An `Address` is a machine and a port: `new Address(ip, 8080)`,
  `Address::loopback(8080)`, `Address::any(8080)`, `Address::parse("[::1]:8080")`. Both
  can be written into a `format` text and compared with `==`. `parse` gives `none` for
  a text that is not an address. An IPv6 address is written the short way, with `::`
  for the longest run of zeros.
- `lookup("example.org", 80)` asks the system for the addresses of a name and gives a
  list of them, each with the port. It fails with `Error::NotFound`.
- A `Listener` waits at a port for programs that connect. `new Listener(port)` listens
  on every IPv4 address of the machine, `Listener::bound_to(ref address)` at one
  address. Port 0 asks the system for a free one; `port()` says which. `accept()` gives
  the next `Connection`, and a `for` loop takes them one after the other.
- A `Connection` is a stream of bytes in both directions. `new Connection(ref address)`
  connects, `Connection::within(ref address, milliseconds)` gives up after a while,
  `Connection::to_host("example.org", 80)` and `to_host_within` take a name and try its
  addresses in turn.
- A `Connection` is a `Reader` and a `Writer` (see "Readers and writers").
  `read(borrow bytes)` gives how many bytes came, at least one, and 0 when the other
  side has ended its writing. `read_exact` fills a slice, `read_all()` gives
  everything up to the end as a `List<uint8>`, `read_text` gives it as a `String`.
  `write(ref bytes)` writes all of the bytes, and so do `write_text` and `write_line`;
  `flush()` is there and has nothing to hand on.
  `end_writing()` says that this side writes no more; the other side can still answer.
- `local()` and `peer()` are the addresses of the two ends. `set_no_delay(true)` sends
  small writes at once.
- Reading and writing take the connection by `ref`, so one task can read while another
  writes. The settings take it by `borrow`.
- A `Datagram` sends and receives single packets. `new Datagram(ref address)` takes a
  port (0 for any). `send_to(ref bytes, ref address)` sends one, `receive_from(borrow
  bytes)` waits for one and gives a `Packet`: its `count` of bytes and its `sender`.
  What does not fit into the slice is lost. After `connect(ref peer)`, `send` and
  `receive` talk to that peer only. `set_broadcast(true)` allows sending to
  `IpAddress::broadcast()`.
- A call that waits can be given a time limit: `set_read_limit(milliseconds)` and
  `set_write_limit(milliseconds)` on a `Connection` and a `Datagram`. When the time is
  over the call fails with `Error::TimedOut`. 0, the start, is no limit.
- A task that waits in one of these calls and is asked to stop (`cancel`, or the time
  limit of its group) comes back with `Error::Cancelled`. It finds out within 20
  milliseconds: a waiting task looks up that often, as one that waits at a channel
  does. `lookup` is the one call that cannot be stopped this way.
- Every call that can fail gives a `T!` with a built-in `Error`: `ConnectionRefused`
  (nothing listens there), `ConnectionLost` (the other side is gone), `TimedOut`,
  `Cancelled`, `AddressInUse`, `NotFound` (a name without an address),
  `PermissionDenied`, `InvalidArgument`, `Unsupported`, and `Io` for the rest.
- A `Listener`, a `Connection` and a `Datagram` are closed when they die. They can be
  moved into a task and shared between tasks by `ref`.
- A program that imports `std::net` is linked with the socket library on Windows
  (`ws2_32`); on the other systems sockets are part of the C library.
- A connection has one handle: there is no second handle to the same connection.

Many sockets in one task:

```
mut Waiter waiter = new Waiter();
(borrow waiter).watch(ref listener, 0);
for (Ready one in ref (ref waiter).ready(1000)?) {
    if one.key == 0 { ... accept ... } else { ... read from connection `one.key` ... }
}
```

- A `Waiter` watches many sockets for one task, which is told which of them can go
  on, where a task for every connection would be too many. `watch(ref socket, key)`
  watches a `Listener`, a `Connection` or a `Datagram` for something to read (or to
  accept), `watch_writing` for room to write, `watch_both` for both; the key is a
  number of the caller's choice, and a key that is in use is given to the new socket.
  `remove(key)` stops watching.
- `ready(milliseconds)` waits until at least one socket can go on and gives a
  `Ready` for each: its `key`, and whether it is `readable` and `writable`. 0 waits
  for ever. It fails with `Error::TimedOut`, with `Error::Cancelled` when the task is
  asked to stop, and with `Error::InvalidArgument` when nothing is watched. A socket
  that broke is given as ready: the call that follows finds out.
- The waiter does not own its sockets. One that is closed is taken out first.
- `Socket` is the interface of what can be watched; its `handle()` is the number the
  system knows the socket by.

## JSON

```
import std::json;

type Upstream {
    String host;
    uint16 port;
    int? weight;                                  // may be missing: then `none`
}

type Settings {
    @json(name = "listen-port") uint16 port;      // the key is `listen-port`
    List<Upstream> upstreams;
    Map<String, String> headers;
    @json(skip = true) int requests_served;       // never written or read
}

enum Level {
    @json(name = "quiet") Silent = 0,             // written "quiet"
    Loud = 1,                                     // written "Loud"
}

extend Upstream with Json auto;
extend Settings with Json auto;
extend Level with Json auto;

String text = json_encode(ref settings);          // {"listen-port":8080,"upstreams":[...],...}
switch by json_decode::<Settings>(ref text) {
    ok read => { ... }
    error why => { eprintln(ref format "{why}"); }   // `upstreams[1].port`: expected a whole number, found a text
}
```

`std::json` reads and writes JSON: as a `JsonValue` of any shape, or as a value of a
type of the program through the interface `Json`.

- A `JsonValue` is `Null`, `Bool`, `Int` (a number written without a fraction and an
  exponent that fits an `int`), `Float`, `Text`, `Array` or `Object` (its members in
  the order they were added, each key once). `json_parse` and `json_try_parse` read
  one from a text; `json_get`, `json_item`, `json_path`, `json_len`, `json_text`,
  `json_int`, `json_float` and `json_bool` look into one and give a null value, "",
  0 or false for what is not there; `json_object`, `json_array`, `json_of_...`,
  `json_set` and `json_push` build one; `json_to_text` and `json_write` write it,
  compact.
- `Json` is a value that is written as JSON and read back: `JsonValue to_json(ref
  self)`, `Self!JsonReadError from_json(ref JsonValue value)`, and `void!JsonReadError
  read_json(borrow self, ref JsonValue value)`, which reads into a value that is
  there. `read_json` has a body in the interface, `self = Self::from_json(ref
  value)?;`, which a type that implements `Json` by hand uses unless it writes its
  own. `json_encode(ref value)` writes a value as text, and `json_decode(ref text)`
  reads one; its `T` follows from the type it is wanted as, also through `?`:
  `Settings read = json_decode(ref text)?;`.
- The numbers implement it (a whole number is a JSON number without a fraction, read
  back only if it fits the type; a `uint64` above the largest `int` is written as a
  float), and `bool`, `String`, `JsonValue` (as it is), `T?` (`none` is `null`),
  `List<T>` (an array), `Map<String, T>` (an object, in the order of the map), and
  tuples of two and three parts (an array of as many items).
- `extend Type with Json auto;` writes it for a `type`, generic or not: it is an
  object with a member for each field, in the order of the fields, keyed by the
  field's name. Every field's type implements `Json`; a generic one needs `Zero` too
  (`extend<T: Json + Zero> Box<T> with Json auto;`), see below. What `auto` writes
  is reached from the file of `std::json`, so `import std::json;` is all the file
  needs.
- Reading a value of such a type starts from its zero, `new Self()`, and reads every
  field that is not skipped. So every field has a zero (a `JsonValue` field has none:
  a `JsonValue?` or a `List<JsonValue>` does; an enum has one if a variant of it is
  numbered 0, as in `enum Level { Low = 0, High }`, and one whose variants carry
  something has none: a `Shape?` or a `List<Shape>` does). That zero is made on purpose, so it
  gives no info (see "Zero").
- Reading needs the key of every field. A missing one is an error, except for a field
  that is a `T?`, which is then `none`. A key of no field is an error too, so that a
  key written wrong is not lost without a word; `@json(ignore_unknown_keys = true)` on
  the type passes such keys over.
- `extend Level with Json auto;` writes it for an enum, also one with numbers, which are
  not written. A value is the name of its variant, and what it carries:

  ```
  enum Shape { Empty, float Circle, (float, float) Rect, List<int> Path }
  extend Shape with Json auto;

  // Shape::Empty                         "Empty"
  // Shape::Circle(2.5)                   {"Circle":2.5}
  // Shape::Rect(1.0, 2.0)                {"Rect":[1.0,2.0]}
  // Shape::Path(List::of([1, 2]))        {"Path":[1,2]}
  ```

  A variant that carries nothing is a text. One that carries a value is an object with
  the name as its one key, and the value there; one that carries several has an array
  of them there. What the variants carry implements `Json`. Reading takes these forms
  and no other: a variant that carries nothing is not read from an object, nor one that
  carries something from the text alone, and a name is the same to the letter. A number
  that is none of the variants, which an enum with numbers may hold when its value comes
  from C, has no name: it is written as `null`, and is not read back.
- Another form is written by hand, like the number of a variant:

  ```
  extend Code with Json {
      JsonValue to_json(ref self) { return json_of_int(self as int); }
      Code!JsonReadError from_json(ref JsonValue value) {
          int number = int::from_json(ref value)?;
          switch by number as Code? {
              some code => { return code; }
              none => {}
          }
          return new JsonReadError(new String(""), format "{number} is not a `Code`");
      }
  }
  ```

The annotation `@json` (see "Annotations") says how the fields of a type and the
variants of an enum are written:

```
public annotation json(str name = "", bool skip = false, bool ignore_unknown_keys = false) on type, field, variant { ... }
```

- `name` on a field is the key of its member instead of the field's name; without
  it the key is the field's name. On a variant it is the name in JSON instead of the
  variant's own, which is then no name of it any more.
- `skip = true` on a field leaves it out: it is not written, `from_json` leaves it
  zero and `read_json` leaves it as it was. What `auto` writes has nothing for it,
  so its type may be any, also one with no JSON form, like a pointer.
- `ignore_unknown_keys = true` on a type: see above.
- `@json` refuses, where it is written: `name` or `skip` written on a type and
  `ignore_unknown_keys` written on a field, whatever their value ("`@json`: `name` is
  for a field, the key of its member, or for a variant. A type has no key of its own");
  an empty `name` written on a field ("`@json`: an empty `name` is no key: leave `name`
  out, and the key of `b` is its own name") or a variant; `skip` on a variant and
  `ignore_unknown_keys` on an enum or a variant; a field that is not skipped whose
  type has no JSON form, a pointer, a function, a reference, a `str` (a `String` is read
  back), an array or a slice (a `List` is) or a `heap` value ("`@json`: `label` is a
  `str`, and a `str` cannot be read back from JSON (a `String` can): ..."), on the
  field, and for every field without `@json` of its own when `@json` is on the type;
  the same for what a variant carries; two fields with one key ("`@json`: the key `port`
  is also the key of the field `port`: two members of an object cannot have one key");
  and two variants with one name ("`@json`: `Low` is also the name of the variant `Low`:
  reading could not tell the two apart").
- A `JsonReadError` says where and what: its `path` is the keys and places in arrays
  from the value that was read to the one that is wrong (`servers[1].port`, empty for
  the value itself), its `message` what is wrong there: "the key is missing",
  "expected a whole number, found a text", "70000 does not fit in a `uint16`",
  "\"prot\" is not a key of `Server`", "expected an array of 2 items, found one of 3",
  "\"hgh\" is no variant of `Level`: it is `Low` or `High`" with every name there is,
  "expected a variant of `Level`, a text, found 3", "`Circle` carries a value: expected
  an object with the key `Circle`, found the text alone", "`Empty` carries nothing:
  expected the text alone, found an object",
  and for a text that is not JSON "this is not JSON: ..., at byte 17". In a `format`
  text it is "`servers[1].port`: the key is missing".

## Tests

```
// shapes_test.hkl
import std::test;
import shapes;

void test_area() {
    check_equal(ref area(new Rect(2, 3)), ref 6, "a rectangle of two by three");
}

void! test_reading() {
    Shape made = read_shape("circle 2")?;
    check(made == Shape::Circle(2), "a circle is read");
    return;
}
```

```
hklc test                 the tests below this directory
hklc test shapes_test.hkl one file
```

- A test is a function without parameters whose name starts with `test_`. A file of
  tests has a name that ends in `_test.hkl` and no `main`: `hklc test` writes the one
  that runs them. It imports what it tests like any other file of its package.
- `hklc test` builds each file of tests and runs every test as a program of its own.
  A test that stops the program therefore hides no other. It says `ok` or `FAILED`
  for each with the reason, then how many ran and failed, and ends with exit code 1
  if any failed.
- A test fails when a check does, when it stops the program (`panic`, an index out of
  range), when it hands back an error (a test may return a `T!`), or when it does not
  free what it allocated and `HKL_LEAK_CHECK` is set.
- The checks are in `std::test`. Each takes a text that says what should hold, which
  is shown when it does not; the test goes on after a check that fails, so one run
  shows everything that is wrong:
  - `check(condition, what)`;
  - `check_equal(ref found, ref wanted, what)` and `check_differs`, which show the
    values (their type implements `Show`);
  - `check_works(ref result, what)` and `check_fails(ref result, error, what)` for
    something that can fail;
  - `check_some(ref value, what)` and `check_none` for a value that may be missing;
  - `fail(what)` says outright that the test failed.
- A check says what failed, not where: the text is what finds it.
- `--release` and the other words of `build` work with `test`; `--target` does not,
  because the tests are run.

## Namespaces

```
namespace geo {
    public type Point { public int x; public int y; }
    public int area(copy int w, copy int h) { return w * h; }

    namespace inner {
        public int twice(copy int n) { return n * 2; }
    }
}

geo::Point p = new geo::Point(1, 2);
int a = geo::area(3, 4) + geo::inner::twice(5);
```

- Every file is a namespace. It is named by the last part of its module path, `shapes`
  for `import geometry::shapes;`, or by what `as` says.
- `namespace name { ... }` declares a namespace in a file or in another namespace. It
  may hold everything a file may hold, except imports. `namespace` is a reserved word.
- Outside a namespace, its members are written with its name in front: `geo::area`,
  `geo::inner::twice`. Inside it, its own names, those of the namespaces around it and
  those of the file are written plainly, the innermost first.
- A name written plainly is looked for in this order: the local variables; the
  namespace the code is in, then each one around it, out to the file; the names that
  imports bring in; what is there without an import (`std/builtin.hkl`).
- Two imports that bring in different declarations of one name are an error only where
  the name is used plainly: "`trim` is in both `text` and `mine`: write `text::trim` or
  `mine::trim`". Two imports that give the same name to their modules are an error only
  where that name is put in front of another.
- A name with namespaces in front works wherever a name can stand: in calls, as a
  function value, for constants and module-level variables, in types (`geo::Point`,
  `geo::Box<int>`), after `new`, for variants and in patterns (`geo::Shape::Circle r`,
  `geo::limit => ...`), for interfaces in bounds and after `with`, for the length of an
  array (`int[geo::size]`), and for routines after `invoke`. `a::b` is always such a
  name, also where a variable is called `a`.
- `private` and `public` work on a namespace and on its members as on any declaration,
  with the same meaning. Another file sees a member only if it and every namespace
  around it may be used there: `public`, or without a word in a file of the same
  package. `private` is per file, not per namespace: within its file, everything is
  reachable.
- An import brings in the namespaces of the module that the file may use as names:
  `shapes::area`, or with the module in front, `geo::shapes::area`. The members of a
  namespace are never brought in without its name.
- A namespace name is declared once in a scope.
- Names in different namespaces never clash, in the whole program.
- Messages write a name the way the code at that place writes it. Where two different
  things would look the same, both are shown with their namespaces: "expected
  `geo::Point`, found `Point`".

## Concurrency

A program does several things at once by starting routines as tasks. There is no
`async` and no `await`: a task has a stack of its own, so a function is the same
function whether a task runs it or not, and any function can be called from a task. A
task runs on a thread of the operating system for as long as it runs, so it has a
stack to itself and may call anything, also what waits. Tasks share threads: a thread
whose task is done runs the next one. A task that waits keeps its thread while it
waits. On systems other than Windows, threads and locks go through `pthread`, and the
number of processors through `sysconf`.

The words `routine`, `invoke`, `group`, `live`, `wait` and `cancel` are keywords.

`group`, `live<T>` and `routine function<...>` are types of the built-in file
underneath (`Group`, `Live<T>` and `RoutineFunction<F, L>`, where `L` is the tuple of
the types of the live values), but the compiler writes them in its messages the way a
program does: `group`, `live<float>`, `live<float, int>`, `routine function<int(char)>`,
`routine<float, int> function<int(char)>`. A program writes them with their keywords
only, so that each has one spelling: written in a program, `Group`, `Live` and
`RoutineFunction` are an error that names the keyword ("`Group` is how the built-in
file names this type underneath its keyword, and a program writes the keyword:
`group`, as in `group tasks;`"). A type of the program that has one of these names is
its own; the keywords still mean the types of the built-in file.

### Routines

```
routine int checksum(ref str text) { ... }

int sum = checksum("abc");               // an ordinary call, it runs right here
```

- `routine` in front of a function says that it may be started as a task. It stays an
  ordinary function: it can be called from anywhere, and it can call anything.
- The compiler checks a routine where it is declared:
  - a `copy`, `deep` or `move` parameter, and the result, need a type that can be sent
    to another task;
  - a `ref` parameter needs a type that can be shared between tasks;
  - a `borrow` parameter needs a type that can be sent to another task: the borrow
    checker keeps everything else away from the value while the task runs, but not
    from what the value shares with others, like a `Shared` owner whose other owners
    stay behind. `routine void grow(borrow List<String> items)` is fine;
    `routine void bump(borrow List<Shared<Cell<int>>> owners)` is refused.

  For a generic `T` this is checked where the routine is used.
- Whether a type can be sent, and whether it can be shared, follows from its fields.
  There is no annotation, as with copying. A `ptr<T>` can be neither; a type that is
  built on `ptr` says so itself, with the interfaces `Send` (can be sent) and `Share`
  (can be shared), and with `unsafe`, since the compiler cannot check it:
  `unsafe extend T with Send { }`. For a generic type, the bounds of such a block say
  when it can be sent or shared: `unsafe extend<T: Send> Lock<T> with Share { }`.
- A method can be a routine; `self` counts as a parameter.
- Only a named function can be a routine. There is no routine closure.

### Starting a task and waiting for it

```
group tasks;
mut int[25] results = [0; 25];
for (uint8 i in 0..25) {
    results[i] = invoke checksum(ref texts[i]) in tasks;
}
wait tasks;                               // from here on `results` can be read

int now = wait invoke checksum("abc");    // start one task and wait for it right away
```

- `invoke f(arguments)` starts the routine `f` as a task. The arguments are passed as
  in a call. Calling `f` without `invoke` runs it right there, as always.
- A `group` holds tasks. `invoke ... in tasks` puts the new task into the group
  `tasks`. An `invoke` without `in` belongs to the function it is written in.
- `wait tasks;` waits until every task of the group is done. A group that is not
  waited for is waited for where it dies, and the tasks of a function before the
  function returns. No task is still running when what started it is gone.
- Waiting is always written. `int n = invoke f();` does not wait; `wait invoke f()`
  does, and gives the result.
- The result of a task goes to the place the `invoke` is assigned to. The place is
  written when the task is done, and cannot be used before the wait. In a loop, an
  element of an array can be that place if its index is the variable of the loop
  right around the `invoke`, so that no two tasks write the same element.
- Where the number of tasks is not known beforehand, the `invoke` gives a handle, a
  `Task<T>`, that can be stored, in a list for example; `wait` on the handle gives the
  result: `Task<int> t = invoke work() in tasks;` and `int n = wait t;`. An `invoke`
  gives a handle wherever it is not assigned to a place of the result's type, not
  used as a statement, and not behind `wait`. `wait` uses
  the handle up, wherever it is written: `println(ref wait next);` in a loop over
  `(borrow handles).drain()` waits for each handle once.
- A handle cannot leave the function it was made in: no function, method or closure
  hands back a type that holds one (a `Task<int>`, a `List<Task<int>>`, a
  `Task<int>?`, a type with a field that holds one), nor a reference to a handle
  (`ref Task<int>`).
- What is passed with `ref` or `borrow` stays borrowed until the wait. So
  `invoke add(borrow total)` twice is an error, and a variable that only lives for one
  round of a loop cannot be passed by reference. A `wait` frees it on the path it is
  on: after `if flag { wait tasks; }` the tasks may still run, and what they borrowed
  stays borrowed.
- The result of a routine that can fail (`T!`, `T!E`) must be taken. An `invoke` of
  one that drops the result is an error.
- `return? value;` and `return?;` leave a function early: its own tasks are asked to
  stop and then waited for. A `?` that fails does the same. A plain `return` only
  waits for them. Otherwise `return?` is the same as `return`; in a closure it
  concerns the closure's own tasks, and in a function without tasks of its own it is
  a plain `return`.
- `panic` stops the whole program, in a task as anywhere else.

### Stack size

```
routine int small(copy int n) { ... }                          // the usual size
routine<none><256> int parse(ref str text) { ... }             // 256 kB, no live values

const int parser_stack = 512;
routine<float progress = 0.0><parser_stack> int deep(ref str text) { ... }
```

- A task gets the usual stack of a thread of the system when nothing is written.
- A second pair of `<` `>` gives the size in kilobytes. It is a whole number that is
  known when the program is compiled: a literal or a constant. The size is how far
  the stack of the task can grow.
- The first pair holds the live values, described below. `none` there says that the
  routine has none.

### Live values

A routine can show values to the rest of the program while it is still running.

```
routine<float progress = 0.0> int method(copy char param) {
    ...
    progress = 0.5;
    ...
}

live<float>[25] progress;
group tasks;
for (uint8 i in 0..25) {
    results[i] = invoke<progress[i]> method(('a' as uint8 + i) as char) in tasks;
}
while progress[12] < 1.0 {
    show(progress[12]);
}
wait tasks;
```

- `routine<Type name = value>` declares a live value. Inside the routine the name is a
  variable that can be assigned to. Nothing else can change it. `attach`, `publish`
  and `finish` of `Live<T>`, which the compiler calls where an `invoke` names a live
  value, where the routine assigns to it and where it ends, are not public.
- The starting value is required. It is a number, a name, a call or something in
  parentheses: `>` ends the list, so a comparison stands in parentheses. It is worked
  out where the `invoke` is written and again where the routine starts, so it should
  depend on nothing but constants.
- The type must be one that can be copied.
- The caller keeps the value in a `live<T>` and names it at the `invoke`:
  `invoke<slot> f()`. A `live<T>` has no value before that, and reading it then stops
  the program; from the `invoke` on it has the starting value.
- Two tasks cannot show their live value in the same `live<T>`, whatever groups they
  are in: once a task named it, it is free again only after its group was waited for
  on every path. In a loop, an element of an array whose index is the loop variable is
  a place of its own, as for results.
- Naming one is not required. In an `invoke` without it, and in an ordinary call, what
  the routine assigns is dropped.
- A `live<T>` is read like a `T`: in comparisons and arithmetic, by `copy`, in
  `format "{level}"`, and by `ref` where a `T` is taken. Every read gives a copy of
  the value as it is at that moment. Passed by `ref` where a `live<T>` is taken
  (`routine int watch(ref live<int> level)`), it is the live value itself, and the
  routine can read it too.
- It is the latest value, not a list of all of them: a reader that looks rarely misses
  what was written in between. A channel is for values that must all arrive.
- A live value is assigned as a whole: `status = new Status(10, 200, 1.5);`, not
  `status.done = 10;`. A reader never sees a part of one value next to a part of
  another.
- A routine can have several live values. Each is assigned on its own and kept in a
  `live` of its own:

  ```
  routine<float progress = 0.0, int stage = 0> void work() { progress = 0.5; stage = 3; }

  invoke<p, s> work() in tasks;
  ```

- Values that belong together are one live value, a tuple or a `type`. They are
  written and read together. `live<float, int>` is short for `live<(float, int)>`:

  ```
  routine<(float, int) state = (0.0, 0)> void work() { state = (0.5, 3); }

  live<float, int> slot;
  invoke<slot> work() in tasks;
  ```

- `update()` waits for the next change instead of looking again and again. What it
  gives refers to its `live<T>` and cannot outlive it. The loop ends when the task is
  done:

  ```
  for (Status s in (ref status).update()) {
      println(ref format "{s.done} of {s.total}");
  }
  ```

### Routines as function values

```
routine function<int(copy char)> worker = method;
results[0] = invoke worker('a') in tasks;

routine<float> function<int(copy char)> tracked = method;
results[1] = invoke<progress[1]> tracked('b') in tasks;

function<int(copy char)> plain = worker;
```

- `routine function<...>` is the type of a routine as a value. Only such a value, or a
  routine named right there, can follow `invoke`.
- The types of the live values are part of the type: `routine<float> function<...>`,
  and for several in the routine's order `routine<float, int> function<...>`. An
  `invoke` through the value names them as for the routine itself.
  A routine that has live values also fits the type without them; what it assigns is
  then dropped. It fits the type with all of its live values or with none of them: a
  `routine<float, int> function<...>` does not fit a `routine<float> function<...>`.
- Through a value, the starting values are worked out where the `invoke` is written,
  by code that the value brings along.
- `routine<none> function<...>` is not a type: without live values it is
  `routine function<...>`. At the top level, `routine<none>` and a `<` `>` with a
  starting value in it begin a routine that is declared.
- A routine fits a plain `function<...>` of the same parameters and result. A function
  that is not a routine does not fit a `routine function<...>`.
- The stack size is not part of the type. It travels with the value.

### Groups that live long

```
routine<none><1024> void serve(ref group g, move mut Listener listener) {
    for (Connection c in borrow listener) {
        invoke handle(move c) in g;
    }
}

int! main() {
    group threads;
    invoke serve(ref threads, new Listener(8080)?) in threads;
    // whatever main does itself
    wait threads;
    return 0;
}
```

- A group is declared where it should live: in `main` for the whole run of the
  program, or as a module-level variable. There are no tasks that belong to nothing.
- A group is never moved or handed back; the compiler rejects both. It is passed by
  `ref`, also to routines, so a task can put more tasks into the group it is in.
- A group is a variable of its own: it cannot be a field, be carried by a variant, or
  be inside another value (`List<group>`, `group?`), which could be moved away from
  what its tasks read.
- A group holds on to the tasks that still run. A task that is done is let go of
  when the next one is started in the group, so a group that gets a task for every
  connection of a server does not grow with the connections it has had.
  `examples/http_server.hkl` is such a server.
- Starting a task does not start a thread each time. A thread whose task is done
  waits for the next task, for five seconds, and ends if none comes. A program that
  starts tasks all the time, like a server with a task for every connection, soon
  starts no threads any more; starting a task then costs about as much as waking a
  thread, a hundred times less than starting one. A task with a stack of its own size
  (`routine<none><512>`) gets a thread of its own.
- A task is the same task on a thread that ran others before: its `mut` module-level
  variables start with their declared values, and it is in the group it was started
  in.
- An `invoke` into a group that came in by `ref` takes only what the task can keep:
  arguments passed with `move`, `copy` or `deep`, or a `ref` to a module-level value.
  The function cannot know how much longer than its own variables the group lives.

### Stopping tasks

- `cancel tasks;` asks every task of a group to stop. Nothing is stopped by force.
  It is a call of `hkl_cancel(ref tasks)` in the built-in file, so `cancel 5;` gets
  the message of any argument of a wrong type.
- A task that was asked to stop finds out where it waits in the standard library: in
  `pause` and `pause_for` (`std::time`), in sending and receiving on a channel
  (`std::sync`), and in the waits of `std::net`. The call comes back with the error
  `Error::Cancelled`. It is passed on with `?` like every other error, and everything
  the task holds is released the usual way. Waiting for a lock and reading input do
  not find it out.
- A task that computes for long asks `cancelled()` (`std::sync`) now and then.
- No parameter carries this. Every task knows the group it is in.
- A group can have a time limit: `(ref tasks).limit(milliseconds)` asks its tasks to
  stop when that many milliseconds from now are over. Groups made by its tasks have
  it as well.
- After `wait tasks;` a group that was cancelled, or had a time limit, is as good as
  new.

### Module-level variables

- A `mut` module-level variable exists once for every task. Each task starts with the
  declared value. In a program without tasks there is one of each.
- A task has its own copy of every `mut` module-level variable, so nothing another
  task does changes it. A reference into one is followed as in "Borrow checking".
- The compiler warns where a routine, or something a routine calls, uses one: the
  change is not seen by the other tasks.
- A routine is checked together with every function it calls: none of them may use
  a module-level variable that cannot be shared, and for each `mut` one that they use
  there is a warning at the routine that names the call it goes through. What the
  routine may run without naming it counts too, for the variables that cannot be
  shared: a call of a function value may run any function whose name is used as a
  value and any closure of the program; a method of an interface, called through a
  value of the interface or a generic parameter, may run each implementation of it;
  operators, `deep`, `for`, indexing, `?` and texts with values run the methods of
  their interfaces, or every `at` and `len`; and a task may run every `drop`: "the
  routine `work` may run `bump` through a call of a function value, which gets to the
  module-level variable `counter`: that is a `Cell<int>`, which cannot be shared
  between tasks". The warnings for `mut` ones follow calls by name only. The
  module-level variables of the built-in file are left out of both.
- A module-level variable without `mut` exists once and is read by all tasks. If its
  type cannot be shared, a routine cannot use it, nor can the body of an
  `invoke for`.
- State that tasks change together is a module-level variable without `mut` whose type
  is a lock or an atomic number.
- A variable of C (see "Variables of C") is one place for every task, as it is for C.
  Every use of it is `unsafe`, and what the block promises covers the other tasks, so
  none of the rules above is checked for it and nothing is warned about.

### What tasks share

These are in the standard library, written in hkl.

- Nothing is changed through a `ref`, also not in `unsafe`, except inside one built-in
  cell type, `Cell<T>`. The compiler may rely on that. Everything below is built on
  the cell. `Cell<T>` and the `atomic_...` functions are in the built-in file, and
  `(ref place) as ptr<T>` is the address of a place.
- `Send` and `Share` are said for a type only in the package that declares it:
  "`Cell<T>` is declared in another package, so only that package can say `with
  Share` for it".
- A lock, `Lock<T>`, owns the value it guards. The value is reached only while the
  lock is held.
- Atomic numbers: `Atomic`.
- A flag: `AtomicBool`, with `get`, `set`, `swap` and `replace(expected, value)`. Of
  several tasks that try `replace(false, true)` at once, one gets `true`.
- A lock for a value that is read much more often than changed: `ReadWriteLock<T>`.
  `read(work)` lets any number of tasks read at the same time, `change(work)` gives
  one task the value alone, and `get()` is a copy. A task that wants to change the
  value goes before readers that come later. Inside `read` or `change` the same lock
  is not taken again.
- A value that is made once: `Once<T>`. `(ref table).get(build)` gives the value, and
  the first call makes it with `build`; tasks that ask meanwhile wait for it. It is
  what a module-level variable is that is set up when it is first needed.
- A channel can be asked without waiting: `try_send(value)` gives the value back if
  it could not go (`none` says it went), `try_receive()` gives `none` if nothing is
  there. `send_within(value, milliseconds)` and `receive_within(milliseconds)` wait
  no longer than that and fail with `Error::TimedOut`.
- There is no condition to wait at and no semaphore: a channel, a lock or a `Once`
  says what is meant in the cases they would be used for.
- Channels with a fixed number of places: `Channel<T>`. A channel has a sending end,
  `Sender<T>`, and a receiving end, `Receiver<T>`, each a value that is owned. It is
  closed when the last sending end dies. Receiving gives a `T?`, so a `for` loop takes
  values until the channel is closed. A `Channel` stands in for the end that was not
  handed out yet, and for nothing else: a `for` loop over a receiver ends when the
  last `Sender` is gone, also while the `Channel` is still there.
- A value in a channel goes to another task and waits there until it is received, so
  a channel carries no views: a `T` that is a reference, a slice, a `str`, a function
  value or a value of an interface, or holds one, is refused by `Channel<T>::new` and
  by `send`, `try_send` and `send_within`. Send a `String` instead of a `str`.
- A pointer that counts its owners across tasks: `Shared<T>`. Making one is written
  out, like `heap`. A `Weak<T>` looks at its value without owning it. Both are
  described under "Values with several owners".
- A loop that splits a range into parts and runs them at once, on a fixed number
  of threads: `invoke for`, below. One task per element would be too many.

### Loops that run at once

```
mut int[1000] squares = [0; 1000];
invoke for (int i in 0..1000) {
    squares[i] = i * i;
}
// all parts are done here
```

- `invoke for (Type name in low..high) { ... }` is a statement. The range is split
  into parts of nearly the same size, and the parts run at the same time. Each part
  runs the body for its numbers, in order. The statement ends when all parts are
  done.
- Only a range of whole numbers can be split this way, not a list or an array:
  loop over the numbers of its places instead. The loop variable has the declared
  type, and the bounds are converted as in a `for`. It cannot be `mut`.
- There is one part for every thread, and never more parts than numbers. The number
  of threads is worked out the first time an `invoke for` runs, and kept from then
  on: the number of processors of the machine, or the whole number in the
  environment variable `HKL_THREADS`. An empty range does nothing.
- A part always runs on a thread other than the one of the loop, also when there is
  only one part.
- The threads that run the parts are started the first time an `invoke for` needs
  them, and wait for the next loop after that: one thread for each part, every time,
  would cost more than many loops take. A thread that is done looks for the next loop
  for some tens of microseconds before it sleeps, and so does the loop while its parts
  run. One loop uses these threads at a time; a loop that starts while another uses
  them, in a part of it or in another task, starts threads of its own.
- A part is a task like any other, also on a thread that ran parts before. It has its
  own `mut` module-level variables, which start with the declared value; the compiler
  warns where the body uses one, also through a call, because what the loop does to it
  is not seen after the loop. `cancelled()` works in a part: the parts are in a group
  that is in the group of the task that runs the loop, so what stops that task stops
  them. `panic` stops the whole program.

The parts run at the same time, so the body follows the rules of a routine that
several tasks run at once:

- It may read every variable from around the loop whose type can be shared between
  tasks, and pass it on by `ref`. Otherwise: "the parts of an `invoke for` run at
  the same time and share `cell`, but a `Cell<int>` cannot be shared between
  tasks".
- It may change an element of an array, a slice or a list from around the loop
  through the loop variable: `place[i] = value`, `place[i] += value`, a field of
  the element (`points[i].x = 1.0`), and `borrow place[i]`. Then every part touches
  only its own elements. The type of the elements must be one that can be sent to
  another task. `place` is a variable or a field of one (`self.pixels[i]`), indexed
  right there, and `i` is the loop variable of this `invoke for` itself. `grid[i][j]`
  in an inner `invoke for` over `j` is not such a place: borrow the row first
  (`borrow int[5] row = borrow grid[i];`).
- A place whose elements are changed is used in the loop only like that, at `[i]`:
  reading it as a whole could see what another part is changing.
- What a `heap` value holds is the place that holds the value: `(*boxed).name` is
  `boxed.name`, and `(*boxed)[i] = value` changes the element of this part.
- Nothing else from around the loop is changed or moved in it: "the parts of an
  `invoke for` run at the same time, so `total` cannot be changed in it: only an
  element at `[i]` can". Changing covers assigning, `borrow` (also a method that
  takes its receiver by `borrow`) and an element at another index; moving is "...
  so `name` cannot be moved in it".
- Variables declared in the body belong to the part. Ordinary loops, `continue`,
  `switch by` and `mode` blocks work in it as anywhere.
- The body cannot leave the loop or the function early, since the other parts would
  go on: no `break` (it is an error), no `return` or `return?`, and no `?` that
  would leave the function.
- A task started in the body goes into a group from around the loop:
  `invoke work(i) in tasks`. An `invoke` without a group would belong to the
  function, from several tasks at once. `wait invoke ...` is fine.
- What the body calls, and what it may run without naming it, is checked as for a
  routine: no function it calls, also further down, may get to a module-level
  variable that cannot be shared between tasks: "the body of this `invoke for`
  calls `bump_total`, which gets to the module-level variable `total`: that is a
  `Cell<int>`, which cannot be shared between tasks". A `mut` one gets the warning a
  routine gets.

## Unsafe and C interop

- `unsafe { }` blocks allow raw pointer use.
- `extern "C"` declares C functions. A program is linked with the C library, so its
  functions can be declared and called:

  ```
  extern "C" {
      ptr<uint8> malloc(copy uint64 size);
      int32 snprintf(copy ptr<uint8> buffer, copy uint64 size, copy ptr<uint8> pattern, ...);
      float c_sqrt(copy float value) as "sqrt";
      int write_bytes(copy int32 file, copy ptr<uint8> data, copy uint64 count) as "write" windows "_write";
      int32 c_stat(copy ptr<uint8> path, copy ptr<uint8> out) as "stat" macos x64 "stat$INODE64";
  }
  ```

- `...` after the parameters says that the function takes more arguments, like
  `printf`. What is passed there is a number, a `ptr` or an enum with numbers; small
  numbers are widened the way C does it.
- `as "name"` gives the name the function has in C when it should have another one in
  hkl. A name for one system can follow: `windows`, `linux` or `macos`. After the
  system a processor can follow, `x64` or `arm64`, for a name on that system and
  processor only. Where both fit, the one with the processor is used.
- The processor is the one `--target` names (`x86_64-...` and `amd64-...` are `x64`;
  `aarch64-...` and `arm64-...` are `arm64`). Without `--target` it is the processor
  the compiler runs on. A `--target` that names no processor, like `--target macos`,
  uses no name for one processor.
- A function or variable of C is one symbol of the whole program, found by its name
  in C, whichever declaration names it. Two declarations of one C name, in one file,
  in two packages or in a program and the standard library, say the same of it, or
  it is an error that names the other: "the C function `write` is declared twice
  with other types: here it gives `int32`, in std/builtin.hkl:18 it gives `int`".
  Otherwise one of them would read what C gives as C does not give it.
- They say the same when they are both functions or both variables, with as many
  parameters, both with `...` or neither, and the same type for each parameter and
  the result (with its mode), or for the variable, and both `dynamic` or neither.
  Types are compared after aliases; every `ptr<T>` is the same as every other, as C
  has one kind of pointer whatever two declarations call what it points to; every
  `function<...>` and `extern function<...>` is the same pointer to a function, of
  whatever signature; and an enum whose variants are numbers is its number. Two
  that say the same are fine: two packages may both declare `strlen`.
- The error is at the declaration that is most the program's own: one in the package
  of the main file before one in another package, and that before one in the
  standard library; of two alike, at the later one.
- The name compared is the one the target uses (`as "name"` and the name for the
  system or processor), and only the declarations of the target are compared, those
  in the branches of `when` it takes; `hklc check --all-targets` compares them for
  every target.
- A text written in the program is followed by a zero byte in memory, so
  `str_start("%d\n")` is also a text as C wants it. A `str` that was cut out of another
  one is not: `hkl_c_string(ref text)` makes a copy that is, to be given back with
  `hkl_c_string_free`.
- For code at this level the built-in declarations have: `str_start(ref text)` and
  `str_length(ref text)` to get at the bytes of a text, and `str_from(start, len)` to
  make a text from bytes, which is `unsafe` (nothing checks that the bytes are there,
  or that they stay); `hkl_mem_alloc`, `hkl_mem_realloc` and `hkl_mem_free` for raw
  memory that the leak check counts (`hkl_mem_realloc` of a null pointer is new
  memory), and `hkl_c_string_free`, all `unsafe`; the `atomic_...` and `count_...`
  functions, `unsafe` because they write through any pointer; `wrapping_add`,
  `wrapping_sub` and `wrapping_mul` on every whole-number type, which wrap around
  instead of stopping the program; `size_for::<T>(count)`, the size in bytes of
  `count` values of `T`, which stops the program in every build when `count` is
  negative or the size does not fit an `int`; `on_windows()` and `on_macos()`; and
  `program_args()`. An `if` whose condition is `on_windows()` or `on_macos()`
  generates only the side that holds.
- Calling a function declared `unsafe`, a function of C declared in an `extern` block
  or a function through an `extern function<...>`, turning an `extern function<...>`
  into a pointer or back, following a `ptr` with `*`, making a slice of memory with
  `slice_of`, and using a variable of C (see "Variables of C") need an `unsafe` block.
- The built-in `hkl_empty<T>()`, a value whose every byte is zero, is what the parser
  writes for `live<T> name;` without a value. It is `unsafe`, and the parser writes
  the call inside an `unsafe` block; a program that calls it needs one too.
  `hkl_parallel` (`invoke for`) is not public: the compiler calls it by name.

### Functions that need `unsafe`

```
public unsafe int read_at(copy ptr<int> place) {
    return copy place[0];                       // the body is an `unsafe` block
}

extend Ring {
    unsafe void put_unchecked(borrow self, copy int at, copy int value) { ... }
}

unsafe extern "C" int32 ascending(copy ptr<uint8> a, copy ptr<uint8> b) { ... }

int first = unsafe { read_at(copy start); };
int wrong = read_at(copy start);                // error: `read_at` is declared `unsafe`: calling it needs an `unsafe` block
function<int(copy ptr<int>)> f = read_at;       // error: `read_at` is declared `unsafe`, so it cannot be used as a value: ...

type Counter {
    ptr<int> count;
}

unsafe extend Counter with Share {
}
```

- A function or a method declared `unsafe` can be called only inside an `unsafe`
  block, also from another `unsafe` function. It is for a function whose caller must
  keep a promise that the compiler cannot check: that a pointer leads to a live
  value, that no other task reads the environment, that memory is freed once.
- The word stands after `public` or `private` and before everything else:
  `public unsafe void atomic_store(...)`, `unsafe extern "C" int32 f(...) { }`.
- The body of an `unsafe` function is an `unsafe` block: it may do there what needs
  one without writing one. A closure in it is not part of that block, as in any
  `unsafe` block.
- A function that C declares in an `extern "C" { }` block is called only in `unsafe`
  already; that is the same rule, and `unsafe` is not written there ("a function of C
  is always called in an `unsafe` block, so it is not declared `unsafe`"). A function
  with a body that C calls, `extern "C" int32 f(...) { }`, is called from hkl without
  `unsafe` unless it says `unsafe extern "C"`.
- A function declared `unsafe` is not a value of a `function<...>` type: a call
  through the value would not need `unsafe`. Wrap the call in a function of your own
  that keeps the promise. `unsafe extern "C"` still makes a C function as a value
  (`extern function<...>`): that is called only in `unsafe` anyway, but it does not
  fit a plain `function<...>`.
- A method of an interface is not declared `unsafe`, nor a method in `extend ... with`
  an interface: a call through the interface or through a generic parameter would not
  see it. A routine is not declared `unsafe` either: what needs `unsafe` is called
  inside it.
- Whether a type can be sent to another task (`Send`) or shared between tasks
  (`Share`) follows from what it is made of. A type built on `ptr` that is one anyway
  says so with a promise: `unsafe extend Counter with Share { }`. Without `unsafe`
  that is an error ("a type can be `Share` only by what it is made of, or by a promise
  that the compiler cannot check: write `unsafe extend ... with Share { }`"), and
  `unsafe` goes in front of no other `extend` block. Only the package that declares
  the type makes that promise (see "What tasks share"). A type that may go to another
  task but is used by one task at a time has a field of `std::sync::Unshared`, which
  has no size and takes away `Share` and nothing else: `type Device { Unshared
  one_task; ... }`.

### The pointer to nothing

```
int now = unsafe { c_time(null<int>); };     // C's `time(NULL)`
```

- `null<T>` is the pointer to nothing of type `ptr<T>`, the same as `0 as ptr<T>`. It
  needs no `unsafe`; following it does.
- It fits only a `ptr<T>` of that `T`: `ptr<int> b = null<bool>;` is the error
  "expected `ptr<int>`, found `ptr<bool>`". `T` is any type the program has, also one
  with arguments (`null<Pair<int, bool>>`), a pointer (`null<ptr<uint8>>`) or a
  generic parameter.
- `null` alone is an error: "`null` is the pointer to nothing and needs the type it
  would point at: write `null<int>` for a `ptr<int>`". `null` is a reserved word, so
  nothing else can have the name.

### Structs as values

```
type Vector2 {
    float32 x;
    float32 y;
}

extern "C" {
    Vector2 vector2_add(copy Vector2 a, copy Vector2 b);
}

Vector2 sum = unsafe { vector2_add(new Vector2(1.0, 2.0), new Vector2(3.0, 4.0)); };
```

- A `type` goes to a function of C and comes back from one as a value the way the C
  of the system passes a struct: in registers, on the stack, or as a pointer to a
  copy, as the calling convention of the system and the processor says. hkl does what
  clang does for x64 Windows, x64 Linux and macOS, and arm64 Linux, macOS and Windows.
- Such a `type` is a struct of C: its fields are numbers, `bool`, pointers, enums with
  numbers, C functions as values, arrays of these with at least one element, and
  other such `type`s, and nothing in it owns a resource. Any other `type` there is an
  error that says what C has no type for: "`make_named` is a function of C, which
  gives a struct of C, but C has no struct for `Named`: `Named` owns a resource, which
  C would not release".
- The same holds for a function that C calls (`extern "C"` with a body) and for an
  `extern function<...>`: C calls them with structs as it passes them.
- A type with `pack` or `align` (see "How a type is laid out") goes as C passes the
  struct it is laid out as: a packed one whose fields are not where their alignment
  would put them goes on the stack on x64 Linux and macOS, as C does it.
- Not passed as values, and errors that say so: a `float16` inside a struct, a struct
  without fields, an array without elements (`T[0]`), and a struct to or from a
  function of C that takes more arguments with `...`. Such a value goes by `ptr<T>`.
- The processor decides how a struct is passed. A program that passes one to C as a
  value is built for a processor that is known: the one the compiler runs on, or the
  one `--target` names. With a `--target` that names none, like `--target linux`,
  that is an error that asks for it ("`--target` names it, as in `x86_64-linux-gnu`
  or `aarch64-macos`").
- A `bool` is C's `bool` (`_Bool`): one byte that is 0 or 1. It goes to C and comes
  back as it is: as a parameter, as a result, as a field, and in an
  `extern function<...>`.
- A value of hkl that C has no type for (a `str`, a slice, a tuple, a `T?`, a `T!`, an
  enum whose variants carry something, an array) goes to a function of C declared in
  an `extern "C" { }` block as a pointer to a copy, and comes back through a pointer
  passed first (see "How values are represented" under "Code generation"). A function
  that C calls and an `extern function<...>` take and give none of them.

### Functions that C calls

```
unsafe extern "C" int32 ascending(copy ptr<uint8> a, copy ptr<uint8> b) {
    int32 x = (a as ptr<int32>)[0];
    int32 y = (b as ptr<int32>)[0];
    return if x < y { -1; } else if x > y { 1; } else { 0; };
}

extern "C" int32 triple(copy int32 value) as "hkl_triple" {
    return value * 3;
}

int32 nine = triple(3);                   // an ordinary call, without `unsafe`
```

- `extern "C"` in front of a function with a body makes it a function that C can
  call. It is hkl code like any other function: hkl calls it as always, without
  `unsafe`.
- One that reads or writes through the pointers it is given says `unsafe extern "C"`,
  so that hkl code calls it only in `unsafe` (see "Functions that need `unsafe`").
- Such a function takes and gives values that C has: whole numbers, `float16`,
  `float32` and `float64`, `bool`, enums whose variants are numbers, `ptr<T>`, C
  functions as values (below), and structs of C (see "Structs as values"), each the
  way the C of the system passes it. Its parameters are passed with `copy`. Any other
  type is an error where the function is declared, which says so.
- It has no generic parameters, is not a method and is not a routine: C needs one
  function at one address.
- `as "name"` gives it a name in C as well, for C code of the program
  (`[link] sources` in `hkl.toml`) that calls it by name:
  `extern int32_t hkl_triple(int32_t value);` in C. Without `as`, C reaches it only
  through its address, unless it is an export of a library, which C calls by its own
  name (see "Libraries").
- Only C: `extern "Rust" int32 f() { ... }` is an error. A function with a body
  cannot be inside an `extern "C" { }` block; that block only declares functions of C.

### C functions as values

```
extern "C" {
    void qsort(copy ptr<uint8> base, copy uint64 count, copy uint64 size, copy extern function<int32(copy ptr<uint8>, copy ptr<uint8>)> compare);
    ptr<uint8> dlsym(copy ptr<uint8> library, copy ptr<uint8> name);
}

type Handler {
    uint32 id;
    extern function<uint32(copy uint32, copy ptr<uint8>, copy ptr<uint8>)> on_message;
    ptr<uint8> user;
}

unsafe { qsort((borrow numbers) as ptr<uint8>, 7, 4, ascending); }

Handler handler = new Handler(7, on_message, null<uint8>);
uint32 shown = unsafe { (handler.on_message)(1, str_start("hi"), null<uint8>); };

extern function<float64(copy float64)> c_cos = unsafe { dlsym(library, str_start("cos")) as extern function<float64(copy float64)>; };
ptr<uint8> address = unsafe { c_cos as ptr<uint8>; };
```

- `extern function<Result(copy Type, ...)>` is a C function as a value: the address
  of its code and nothing else, eight bytes, which C takes as a pointer to a function.
  What it takes and gives are values that C has, as for a function that C calls:
  numbers, `bool`, pointers, enums with numbers, C functions as values and structs of
  C.
- It can be a field (a struct that C defines with a function in it then has C's
  layout), a variable, a module-level variable, an element of an array or a list, a
  parameter and a result of an `extern "C"` function, and a parameter and a result of
  any hkl function. It is copied freely, compared with `==` (the same address), and
  sent to and shared between tasks.
- What fits it: a function declared `extern "C"` named right there, and another value
  of the same type. A function that is not declared `extern "C"`, a closure and a
  routine do not fit: C cannot call them, and the message says to declare the
  function `extern "C"`.
- A call through it needs `unsafe`: nothing is known about the code it leads to. It
  is made the way C calls. A call of one that is null stops the program, as an index
  out of range does: "hkl: an `extern function` that is null was called: `draw`",
  with the name of the variable or the field that was called, if it has one. That costs
  one compare next to a call into C, and a table of functions of a library is null
  until it is loaded, so calling one too early is a mistake worth a message rather
  than a jump to address zero. `--release` keeps the check.
- `value as ptr<uint8>` is the address, and `pointer as extern function<...>` makes a
  callable value of an address, which is how a function found with `dlsym` or
  `GetProcAddress` is called. Both need `unsafe`: the pointer is an address the
  program found, and `as` says what code is there.
- A whole number `as extern function<...>` needs no `unsafe`, in a constant and
  anywhere else, as a whole number `as ptr<T>` needs none: it is a number that C
  compares or passes on, like `SQLITE_TRANSIENT`, not code the program found. The null
  value is `0 as extern function<...>`. One that is not given is null (see "Zero").
  Calling one needs `unsafe` as always.
- A function declared `extern "C"` named right there also fits a plain
  `function<...>` of the same parameters and result, since it is hkl code, unless it
  is declared `unsafe extern "C"`. A value of type `extern function<...>` does not: it
  is called only in `unsafe`.
- A function of C declared in an `extern` block is not a value, and a C function
  that takes more arguments with `...` cannot be called through a value.
- `extern function<...>` is the type `ExternFunction<F>` of the built-in file
  underneath, where `F` is the function type, but the compiler writes it in its
  messages the way a program does: `extern function<int32(int32)>`. A program writes
  it so too: `ExternFunction` written in a program is an error that says to write
  `extern function<...>`, as for the other types underneath a keyword (see
  "Concurrency").
- Generic code names it with a generic parameter for the function type:
  `bool loaded<F>(copy extern function<F> command)`, `unsafe extern function<F>!E
  needed<F>(...)`. Such a value is copied, compared, turned into a `ptr<uint8>` and
  back, and stored like any other; it is called only where its function type is
  known, since where `F` is a parameter what it takes is not. Between `<` and `>`
  stands a function type or a generic parameter, nothing else.

A parameter of a function of C declared with a plain `function<...>` type
(`copy function<ptr<uint8>(copy ptr<uint8>)> start`) still takes a function of hkl
named right there, whose parameters and result are numbers and pointers, and hands C
its address. That is what the runtime does with `pthread_create`.
`extern function<...>` is the type to use for anything new: the function that C calls
says so where it is declared, and the value can be kept, stored in a struct and
called.

### Variables of C

```
extern "C" {
    int32 counter;                              // extern int32_t counter;
    uint8[0] sqlite3_version;                   // extern const char sqlite3_version[];
    Point origin;
    extern function<int64(copy int64)> doubler;
    int32 errors as "error_count" windows "_error_count";
    dynamic int32 c_counter;                    // one of a dynamic library (a DLL)
    int32 count_up();                           // functions and variables, in any order
}
extern "C" int32 limit;                         // one on its own

int32 seen = unsafe { copy counter; };
unsafe { counter += 1; }
ptr<int32> at = unsafe { (ref counter) as ptr<int32>; };
str version = unsafe { str_from((ref sqlite3_version) as ptr<uint8>, ...); };
```

- A declaration in an `extern "C"` block without parameters is a variable that C
  defines: a type, a name and `;`. `as "name"` gives its name in C, with the names for
  one system or processor that a function takes. It is a module-level variable of
  the program, `public` or `private` as the block is, and one place for the whole
  program and every task.
- Every use of it is `unsafe`: reading it (a copy), assigning to it, `ref` and
  `borrow` of it or of a part of it, and its address with `(ref name) as ptr<T>`.
  C may read and change it at any time, also from another thread, and nothing checks
  that it does not; what the `unsafe` block promises covers that. Without one it is
  the error "`counter` is a variable of C, which C may change at any time: using it
  needs an `unsafe` block". A reference to it is good as long as the program runs, and
  the borrow checker follows it as one into a `mut` module-level variable.
- Its type is one that C has in memory as hkl has it: a number, `bool`, `ptr<T>`,
  `extern function<...>`, an enum with numbers, an array of those, and a `type` whose
  fields are such and that owns nothing. Anything else, like `str`, `String`, `T?` or
  a tuple, is an error that says so. An array whose length C does not give
  (`extern const char name[];`) is declared with length 0; its address is what is
  used, as for a field of no fixed length.
- C gives it its value: it has no `=` here, is not given a value when the program
  starts and is not released when it ends. A variable that C declares `const` is
  declared the same way; writing it is a mistake that the `unsafe` around it allows,
  and it may fault.
- Two declarations of one variable of C have the same type and are both `dynamic`
  or neither, as two of one function agree (see "Unsafe and C interop"): "the C
  variable `counter` is declared twice with other types: here it is `int32`, in
  counter.hkl:3 it is `int`".
- Only C: `extern "Rust" { int32 x; }` is an error. A variable of each thread
  (`_Thread_local`, `__thread`) has no declaration in hkl.
- `dynamic` in front says that a dynamic library has the variable: a DLL, a `.so`, a
  `.dylib`. On Windows that matters: the import library of a DLL has no symbol for the
  variable itself, only the pointer `__imp_name` to it, and that pointer is how the
  program reaches it, as with `__declspec(dllimport)` in C. A variable of the program
  itself (`[link] sources`) or of a static library (like the GUIDs of `uuid.lib`) is
  reached by its own name, and the linkers find no `__imp_name` for one of a static
  library, so neither way fits both. The header says which it is, as
  `__declspec(dllimport)` does in C, and `hklc bind` writes `dynamic` where it does.
  Without `dynamic`, a variable of a DLL is a link error that names it ("undefined
  symbol: c_counter"), unless a `.def` file exported it without `DATA`: then its name
  is a piece of code that jumps into the DLL, and that is what is read. A declaration
  that is right is part of what the `unsafe` around a use promises, as the types of a
  function of C are. The word is written only in front of a variable: a function of
  a DLL is called through the code that its import library has, by its own name. On
  Linux and macOS the dynamic linker finds a variable by its name either way, and the
  word changes nothing there.

## Libraries

```
# mathlib/hkl.toml
[package]
name = "mathlib"
library = "dynamic"
```

```
// mathlib/lib.hkl
public enum Shape: int32 {
    Circle = 1,
    Square,
    Triangle = 7,
}

public type Point {
    public float64 x;
    public float64 y;
}

List<String> names = starting_names();     // given its value before the first call

public extern "C" int32 triple(copy int32 value) {
    return value * 3;
}

public unsafe extern "C" float64 length_squared(copy ptr<Point> point) as "mathlib_length" {
    return point[0].x * point[0].x + point[0].y * point[0].y;
}
```

```
hklc build mathlib/lib.hkl --header
```

- A package is a library when its `hkl.toml` says `library = "static"` or
  `library = "dynamic"` under `[package]`. `hklc build` then makes the library, not
  a program. It is said in the package and not on the command line: the package is
  then always built the same way, and `check` checks it as a library. Another word
  there is an error that names the file.
- A library is made for C and for what can call C: C and C++ programs, Python, game
  engines that load plugins, and hkl programs. hkl code is shared with hkl code as a
  package (`[dependencies]`); there is no library of hkl for hkl.
- The library is written next to the main file and named after the package, the way
  the system names libraries:

  | | Windows | Linux | macOS |
  |---|---|---|---|
  | `"dynamic"` | `mathlib.dll`, and `mathlib.lib` to link with it | `libmathlib.so` | `libmathlib.dylib` |
  | `"static"` | `mathlib.lib` | `libmathlib.a` | `libmathlib.a` |

  `-o` gives the path of the library; the import library and the header go beside
  it. `--header` writes the header, `mathlib.h` (see below).
- The exports of a library are the `public` functions of its main package, in any of
  its files, that are declared `extern "C"` with a body. C calls each by its name, or
  by the name `as "name"` gives it (`mathlib_length`). Only they are seen from
  outside the library; on Windows a dynamic library exports them.
- A library has no `main`: one is an error, "a library has no `main`: C calls its
  exports instead". A library that exports nothing is an error, and so is an export
  whose name in C is that of another export, starts with `hkl_` like the names of the
  runtime, or is that of a function of C that the program declares.
- An export takes and gives what any function that C calls does (see "Functions that
  C calls"): whole numbers, `float16`, `float32` and `float64`, `bool`, enums with
  numbers, `ptr<T>`, `extern function<...>` and structs of C. A struct that an export
  takes or gives as a value is written into the header with its fields, so all its
  fields are `public` and it has no generic arguments; otherwise that is an error,
  "the export `hidden` takes or gives a `Hidden` as a value, so C needs its fields:
  make every field `public`, each a value that C has". That is enough for an
  interface of C, but it is written the way C writes one: a text is a `ptr<uint8>`
  with a length (or a zero at its end), a large struct goes by `ptr<T>`, a failure is
  a number that says which, a result that is more than a number is written through a
  `ptr<T>` that the caller gives, and something the library keeps for the caller is a
  `ptr<T>` to a type C does not look into, with an export that makes it and one that
  frees it.
- Everything else in the library is its own: the functions and module-level
  variables of the program, the standard library and the runtime of
  `std/builtin.hkl`. A library is compiled as one text, as `--debug` builds are,
  and all of that is `internal` in it. So two static libraries of hkl in one program,
  or a static library of hkl in an hkl program, do not clash: each has its own
  runtime, with its own allocations, output and threads.
- A dynamic library is linked with what `[link]` in `hkl.toml` names. A static one
  holds the code of the package and its C files (`[link] sources`); the program it
  goes into is linked with the libraries `[link]` names, and with the C library. On
  Linux and macOS that program is also linked with `-lm -pthread -ldl`, as hklc links
  its own programs; on Windows a library that imports `std::net` needs `ws2_32`.
- `--release` and `--debug` build a library as they build a program; `--shared-libc`
  makes a dynamic library for Windows use the C library of the machine.
- `hklc run` refuses a library, as there is nothing to run. `hklc test` builds the
  tests of a library's package as programs.

Starting and ending:

- The first call of an export sets the library up: its module-level variables get
  their values, in the order they are declared, once, whatever thread makes the
  call. A call on another thread at the same time waits for that.
- A `mut` module-level variable exists once for every thread, as for every task: a
  thread of the program that calls an export for the first time gets its own, with
  the declared values. A function of the library that C reaches only through its
  address, and not by an export, gets no such start: it is called after an export.
- After every call of an export, what it wrote to the output has gone out. The
  output of a library and that of the program that calls it are kept apart until
  then: an hkl program calls `flush()` (`std::io`) before it calls a library, where
  the order of the lines matters.
- When a dynamic library is unloaded, or the program ends, the values of the
  module-level variables are released: those without `mut`, and the `mut` ones of the
  thread that unloads it. Those of the other threads that called it are not.
- A dynamic library that has started a thread, for a task or for `invoke for`, stays
  loaded until the program ends: those threads wait for more work in its code.
  Unloading it then only gives back the handle.
- What stops a program stops the program that the library is part of: an index out
  of range, a number that does not fit, a `panic` or an `assert` write their message
  to the error output and end the whole program with exit code 101, not only the
  call. An export checks what C gives it before it uses it.
- A library does not check for leaks with `HKL_LEAK_CHECK`: the program may still
  hold what the library handed out. `program_args()` and `args()` (`std::env`) are
  empty in a library.

### The header

```
/* The exports of the library `mathlib`, written by hklc. */

#ifndef MATHLIB_H
#define MATHLIB_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef int32_t Shape;
#define Shape_Circle ((Shape)1)
#define Shape_Square ((Shape)2)
#define Shape_Triangle ((Shape)7)

typedef struct Point Point;

struct Point {
    double x;
    double y;
};

int32_t triple(int32_t value);
double mathlib_length(Point *point);

#ifdef __cplusplus
}
#endif

#endif /* MATHLIB_H */
```

- `hklc build --header` writes the header of a library next to it, named after the
  package. It declares every export by its name in C, with its parameters named as
  in hkl, and the types they use. It has the usual guard against being read twice,
  and `extern "C"` for C++.
- `int` and `int64` are `int64_t`, the other whole numbers `int8_t` to `uint64_t`;
  `float` and `float64` are `double`, `float32` is `float`, `float16` is `_Float16`,
  `bool` is the `bool` of `stdbool.h`.
  `ptr<T>` is `T*`, and `ptr<T>` of a type C has no name for is `void*`. An
  `extern function<int32(copy int32)>` is `int32_t (*)(int32_t)`.
- An enum with numbers is its type of number, with a name for each variant:
  `Shape_Triangle`.
- A `type` of the program that an export uses is a `struct` of the same name. C sees
  its fields when all of them are `public` and each is a number, a `bool`, a
  pointer, an enum with numbers, an `extern function<...>`, an array of these or
  another such `type`; hkl lays it out as C does. Any other is declared without its
  fields, and C only holds a pointer to it.
- A `type` with `pack` is written between `#pragma pack(push, 1)` and
  `#pragma pack(pop)`, which every C compiler reads. One with `align` is
  `struct MATHLIB_ALIGNED(16) Block { ... }`: the header defines that word as
  `__declspec(align(16))` for MSVC and as `__attribute__((aligned(16)))` for the
  others, and names it after the library. So C lays them out as hkl does.

### Linking with a library

```
# hkl.toml of a program
[link]
libraries = ["mathlib", "first"]
search = ["../libs"]
```

```
extern "C" {
    int32 triple(copy int32 value);
    float64 mathlib_length(copy ptr<Point> point);
}

int32 nine = unsafe { triple(3); };
```

- An hkl program uses a library, of hkl or of C, by naming it under `[link]` and
  declaring its functions in an `extern "C" { }` block. A static library becomes part
  of the program; a dynamic one is looked for where the program runs: beside it on
  Windows, on the paths of the system (`LD_LIBRARY_PATH`) elsewhere.
- The compiled program comes before the libraries on the linker's command line, so a
  static library gives it what it uses.

### Loading a library while the program runs

```
import std::library;

Library math = Library::open("mathlib")?;           // mathlib.dll, libmathlib.so, libmathlib.dylib
extern function<int32(copy int32)>? triple = unsafe { (ref math).find_function("triple"); };
switch by triple {
    some call => { int32 nine = unsafe { call(3); }; }
    none => { println("mathlib has no triple"); }
}
ptr<uint8>? counter = unsafe { (ref math).find_data("counter"); };
```

- `Library::open(path)` opens a dynamic library: the file at `path`, or, for a plain
  name without a directory and without a dot, the file that
  `library_file_name(name)` gives (`mathlib.dll`, `libmathlib.so`,
  `libmathlib.dylib`), where the system looks for libraries. It fails with a
  `LibraryError`, whose `message` is what the system says: what `dlerror` gives, or
  on Windows the file and what `FormatMessage` says about `GetLastError`. `?` turns
  it into `Error::NotFound` in a function that fails with the built-in `Error`.
- The library is closed when the `Library` dies.
- `find_function(name)` gives the function of the library with that name in C as an
  `extern function<...>?`, `none` if there is none. The type it is stored into says
  how it is called, and nothing checks that the library's function takes and gives
  that, so finding it is `unsafe`, as calling it is.
- `find_data(name)` gives where a variable of the library is, as a `ptr<uint8>?`;
  `unsafe` too. A variable of a library that the program is linked with is declared
  instead (see "Variables of C").
- A function or a place found in a library belongs to it: it is not used after the
  `Library` is gone. An `extern function<...>` is a plain address that can be copied
  anywhere, so nothing can check this; it is part of what the `unsafe` around the
  finding promises.
- A `Library` can be sent to another task and shared between tasks.

### Binding a C library

```
hklc bind sqlite3.h --link sqlite3
```

```
sqlite3/hkl.toml     [package] name = "sqlite3", [link] libraries = ["sqlite3"]
sqlite3/raw.hkl      every declaration of sqlite3.h as hkl declares it: written by the command
sqlite3/lib.hkl      the safe layer: written by hand
```

```
import sqlite3;          // lib.hkl, what a program uses
import sqlite3::raw;     // the declarations of C, called in `unsafe`
```

- `hklc bind <header.h>` makes a package of hkl from the header of a C library. The
  options: `--link <library>` (any number of times) for `[link] libraries`,
  `--name <package>` (the name of the header in small letters without one), `-o
  <directory>` (the name of the package without one), `-I <directory>` and `-D
  <macro>[=<value>]` as the C compiler takes them, `--target <system>` (see below),
  `--include-all` and `--check` (both below).
- It writes `raw.hkl` every time: the raw layer, what the header declares, written as
  hkl declares it and called in `unsafe`. Its head says that it is generated and not
  to be changed, the command that made it, the version of clang and the target. With
  `--target` it writes the file of `raw` for that target instead, `raw.linux-x64.hkl`
  (see "The target" below).
- `lib.hkl`, the main file of the package, is the safe layer: it gives the
  declarations of C types and functions that keep what C asks for, who owns what, how
  long a pointer is good, which number is a failure. None of that is in a header, so
  it is written by hand. The command writes `lib.hkl` only where there is none, as a
  start that imports `raw` (`import raw;`, a module of the same package), and never
  changes it after that. `hkl.toml` is written the same way, once: the name of the
  package and `[link] libraries` from `--link`. Running the command again makes
  `raw.hkl` (or the file for its `--target`) anew and nothing else.
- The header is read by clang, the C compiler that builds every program (or what
  `HKL_CC` names), three times: `clang -E -dD` for the macros and for which file is a
  header of the system, `-Xclang -ast-dump=json` for the declarations, and once more
  for a small C file that includes the header and asks clang what the header does not
  say in words: the size, the alignment and the place of every field of every struct,
  how large each enum is and whether it has a sign, and the value of every macro,
  also of one that is a number made a pointer, as the number (`(uintptr_t)(MACRO)`).
- What is bound is what the header and the headers that are not the system's declare:
  those that clang finds through the directory of the header or `-I`, not through the
  directories of the C library or the SDK (`-isystem` makes another directory one of
  them). A library's headers are its own, so `sqlite3.h` gives sqlite3 and not
  `stdio.h`. A declaration of a header of the system is written too where a bound one
  needs it: a struct used as a value in full, one only pointed at as a type without
  fields, and a typedef such as `size_t` as what it stands for. `--include-all` binds
  every declaration of every header, for a header that is the system's, like
  `windows.h`.

How C becomes hkl:

| C | hkl |
|---|---|
| `signed char`, `short`, `int`, `long long` | `int8`, `int16`, `int32`, `int64` |
| `unsigned char`, `unsigned short`, `unsigned int`, `unsigned long long` | `uint8`, `uint16`, `uint32`, `uint64` |
| `char` | `int8` where it has a sign (x64, and arm64 on Windows and macOS), else `uint8` |
| `char *`, `const char *`, `char **` | `ptr<uint8>`, `ptr<ptr<uint8>>`: a pointer to `char` is text |
| `long`, `unsigned long` | `int32`, `uint32` on Windows; `int64`, `uint64` elsewhere |
| `size_t`, `int32_t`, `intptr_t`, ... | what the typedef of the C library stands for: `uint64`, `int32`, `int64`, ... |
| `float`, `double`, `_Float16` | `float32`, `float64`, `float16` |
| `long double` | `float64` where it has 8 bytes (Windows, macOS on arm64); elsewhere hkl has no such number |
| `bool`, `_Bool` | `bool` |
| `T *`, `const T *` | `ptr<T>`: `const` is left out everywhere |
| `void *` | `ptr<uint8>` |
| `T (*)(A, B)` | `extern function<T(copy A, copy B)>` |
| `T[4]`, `T[]` at the end of a struct | `T[4]`, `T[0]` |
| `struct S { ... }` | `public type S { ... }` with public fields and `extend S with Zero { }` |
| `#pragma pack(2)`, `__declspec(align(16))` on a struct | `public type S pack 2 { ... }`, `public type S align 16 { ... }` |
| `struct S;`, whose fields C does not show | `public type S { }`, used through `ptr<S>` |
| `union U { ... }` | `public type U { public uint64[2] bits; }` with `as_x()` and `U::of_x(value)` |
| `enum E { A, B = 4 }` | `public type E = int32;` and `public const E a = 0;`, `b = 4` |
| `typedef T Name;` | `public type Name = T;` |
| a function, also with `...` | a declaration in `public extern "C" { }` |
| `extern int counter;`, `extern const char version[];` | `int32 counter;`, `int8[0] version;` in `public extern "C" { }` |
| `#define LIMIT 64`, `#define NAME "text"` | `public const int32 limit = 64;`, `public const str name = "text";` |
| `#define SQLITE_TRANSIENT ((sqlite3_destructor_type)-1)` | `public const Sqlite3_destructor_type sqlite_transient = -1 as Sqlite3_destructor_type;` |

- Names stay those of C where hkl can write them. A type starts with an uppercase
  letter in hkl: `sqlite3` is `Sqlite3`, `_iobuf` is `C_iobuf`. A struct named by a
  typedef has the typedef's name (`typedef struct z_stream_s { ... } z_stream;` is
  `Z_stream`). A value, a function or a field starts with a small letter: one without
  small letters is made small as a whole (`SQLITE_OK` is `sqlite_ok`), another up to
  the word that starts in uppercase (`SDL_Init` is `sdl_Init`, `CreateFileA` is
  `createFileA`). A word of the language gets `_` at its end (`type_`, `move_`), and so
  does a name that another already has, like a macro `MAPPING_NAME` next to a
  function `mapping_name`. A function whose name changed keeps its name in C with `as
  "SDL_Init"`; a comment says the name in C of every other value whose name changed.
  A parameter keeps the name C gives it, also one that a constant has, which it then
  hides (see "Variables and mutability"); two parameters of one function with the
  same name, or one named by a word of the language, get `_` too.
- An enum of C is open: C may give a value that none of its names has, and flags are
  combined with `|`. So it is an alias of a type of number and a constant for each
  name. Two names for one number are two constants. An enum with numbers of hkl would
  hold an unknown value safely too, but hkl could not make a combination of flags or
  a value that only a newer library knows, and the names would be written `E::Name`
  instead of C's `NAME`. The safe layer can make one where the values are known.
- The type of number is the same on every system. C leaves the sign of an enum
  without a fixed type to the compiler: MSVC makes it `int`, GCC and clang `unsigned
  int` when no value is negative. Only the sign differs, not the size, and C gives
  each name the type `int`. So an enum of 4 bytes is `int32` when all its values fit
  one, else `uint32` when none is negative, on every system; a comment says so where
  the compiler of the target gives it the other sign. The bits C gets and gives are
  the same either way: a 32-bit number goes to C and comes back as its 32 bits, and a
  value of C above the largest `int32` that no name has is negative in hkl, which `as
  uint32` gives back. So one `lib.hkl` passes the constants to C, and compares what C
  gives with them, the same way for every target. An enum with a fixed type (`enum E :
  uint8_t`) has that type, and one whose values need more than 4 bytes, or that has
  negative values and values above the largest `int32`, has the type the compiler of
  the target gives it.
- A macro without parameters whose value clang works out to a whole number, a number
  with a fraction or a text is a constant, of the type C gives the value. So is one
  whose value is a whole number made a pointer or a pointer to a function, like
  `SQLITE_TRANSIENT` or `INVALID_HANDLE_VALUE` (`((HANDLE)(LONG_PTR)-1)`): a constant of
  the type of the macro, the number with `as` (see "Constants and type aliases"). The
  others, and the macros with parameters, are listed at the end of `raw.hkl`.
- A pointer to C's `char` is a `ptr<uint8>`, also through a typedef of `char`
  (`LPCSTR`): it is text, and text in hkl is bytes, what `str_start` gives, so a
  text goes to C without `as`. The bytes are the same whether `char` has a sign or
  not, so the layout is that of C. `char` as a value, a field or the element of an
  array keeps its sign (`int8` on x64), which is what C computes with.
- A variable of C (`extern int counter;`) is declared in `public extern "C" { }` after
  the functions (see "Variables of C"): `as "name"` where its name changed, `dynamic`
  where the header declares it `__declspec(dllimport)`, a comment where C declares it
  `const`, and length 0 for an array whose length C does not give.
- A struct is laid out by hkl as C lays it out: every field in its order, aligned as C
  aligns it. The command compares the place of every field and the size and alignment
  of the struct with what clang says. Where C packs a struct (`#pragma pack`,
  `__attribute__((packed))`) or aligns it more than its fields (`_Alignas`,
  `__declspec(align(16))`), it is written with the `pack` and `align` that lay it out
  as C does (see "How a type is laid out"), as in
  `public type IMAGE_DOS_HEADER pack 2 { ... }` and `public type M128A align 16 { ... }`.
  The command tries `align` alone, then `pack` 1, 2, 4 and 8, then each with `align`,
  and takes the first that puts every field where C has it.
- A struct that none of these lay out as C does is kept as its bytes
  (`public uint8[5] bits;`), with a comment that says why and lists its fields of C:
  one with a field that C aligns more than its type (`_Alignas` on a field), or a
  packed one with a field that asks with `align` for more than the packing (MSVC and
  GCC do not agree where that goes, so hkl has no such type). A struct that C aligns
  to more than 16 bytes is kept as bytes aligned to 16, and the comment says so. A
  field of a type hkl cannot write (a `long double` of 16 bytes, a vector) is kept as
  its bytes the same way, in a struct that keeps its other fields.
- Bit-fields one after another are one field of numbers of their size (`bits`), from
  the end of the field before them to where the next one starts; a comment names
  them, in their order. Where each one lies is up to the C compiler of the target.
- A struct or a union without a name in a struct is a type of its own, named after
  the struct and its field (`Shape_color`), or, as an anonymous member whose fields C
  reaches directly, a field `anonymous` of the type `Shape_anonymous`.
- A union is a struct of numbers as large and as aligned as the union, with
  `align 16` for one that is aligned to 16, and with `as_x(ref self)` to read it as
  its member `x` and `U::of_x(value)` to make one with `x` set. As a value it goes to
  C as that struct, which is how C passes a union of whole numbers and pointers.
  Reading a member that holds a `bool` is `unsafe`: the bytes may be another number
  than 0 or 1.
- A pointer to something hkl cannot write (a C function that takes `...`, a vector
  type) is a `ptr<uint8>`, and a comment says what it points at.
- A function that takes or gives a struct or a union as a value is declared with it
  (see "Structs as values"), unless hkl would not pass it as C does: a struct that is
  kept as its bytes, a union with a number with a fraction in it anywhere inside (C
  passes that in the registers for such numbers, and hkl keeps a union as whole
  numbers), and a `_Float16` or an array without a length in it. A function with such
  a value is left out.
- Left out, and listed at the end of `raw.hkl` with the reason: a function that takes
  or gives as a value what hkl would not pass as C does (above), one that takes a
  `va_list` (a pointer to one, `va_list *`, is a `ptr<uint8>` like a pointer to
  anything else hkl cannot write: C takes NULL there), one whose body is in the
  header (`static inline`: the library has no such function), a variable of each
  thread (`_Thread_local`, which hkl has no declaration for) or of the header itself
  (`static`), a typedef of a type hkl cannot write (a function type itself, not a
  pointer to one), and a function or a variable that needs one.

The target:

- `raw.hkl` is made for one target: the size of `long`, whether `char` has a sign and
  the layout of structs differ between systems (the type of an enum does not, see
  above), and a header may
  declare other things for another one. It is made for the system the command runs
  on, or for what `--target` names, as `hklc build --target` does: `hklc bind
  --target x86_64-linux-gnu zlib.h`.
- With `--target`, the file is named for the target: `raw.linux-x64.hkl`, or
  `raw.linux.hkl` for a `--target` that names no processor. Its head says which
  target it is for. Without `--target` it is `raw.hkl`, for the machine the command
  runs on.
- A package for several systems has a file of `raw` made on or for each, beside one
  `lib.hkl` and one `hkl.toml`, and `import raw;` takes the one for the target a
  program is built for (see "Files for one target"):

  ```
  zlib/hkl.toml
  zlib/lib.hkl                the safe layer, for every target
  zlib/raw.windows-x64.hkl    hklc bind zlib.h --target x86_64-windows-msvc -o zlib
  zlib/raw.linux-x64.hkl      hklc bind zlib.h --target x86_64-linux-gnu -o zlib
  zlib/raw.linux-arm64.hkl    hklc bind zlib.h --target aarch64-linux-gnu -o zlib
  zlib/raw.macos-arm64.hkl    hklc bind zlib.h --target aarch64-apple-macos -o zlib
  ```

  A program built for a target with no file of `raw` stops at the import with an
  error that names the files there are and the command that makes the missing one.
  A `raw.hkl` beside them is taken for every target that has no file of its own. Such
  a package can be a repository of git of its own, taken as a dependency with `git`
  and `version`.

`--check`:

- `hklc bind --check` also builds two programs and compares what they print: one of
  hkl that prints the size and the alignment of every struct of `raw.hkl` and where
  each of its fields is, and one of C, compiled with the header, that prints the same
  with `sizeof`, `_Alignof` and `offsetof`. Every difference is an error that names
  the struct and the field ("struct `Shape`: the field `depth` is 40 in C and 44 in
  hkl"), and the command then fails. The programs are run, so `--check` checks for the
  system the command runs on: without `--target`, or with one that names that system
  and its processor (`--target x86_64-linux-gnu` on Linux on x64), which writes
  `raw.linux-x64.hkl`. A `--target` that names another system is an error with `--check`.

## Code generation

The compiler generates LLVM IR and has clang turn it into a program:
`hklc build file.hkl [-o program]`. `hklc run file.hkl` builds and runs.

- `hklc run file.hkl -- one two` hands what follows `--` to the program, as its
  arguments after its own name. `--` is only for `run`.
- `hklc run` ends with the exit code of the program. On Windows a program that
  crashed ends with the code of the exception, and `hklc run` says which one, as in
  "the program crashed with the exception 0XC0000005"; elsewhere a program ended by a
  signal gives 128 plus the signal.
- The IR is an in-between step that nobody needs to see. It is written where temporary
  files go and removed after the build; the only thing a build leaves is the program
  (and, for `--debug`, what the debugger needs). `hklc build --keep-llvm` leaves the IR
  of the whole program next to it as `program.ll`, and `hklc emit-llvm` prints it.
- A program is compiled in units: every file is one, and so is every
  `namespace name { ... }` in a file (one inside another is a unit of its own too). Each
  unit becomes IR and an object file of its own; clang compiles them at the same time,
  and they are linked into the program. How that works is described under "The
  compiler".
- The runtime (memory, output, the checks that stop a program) is hkl code in the
  built-in declarations and is compiled like everything else, as the unit
  `std.builtin`. The only thing a program is linked with is the C library; on Linux
  and macOS also with `-ldl`, because `std::env` asks the C library where its list of
  all variables is.
- Every function without generic parameters is compiled, in the unit that declares
  it, whether the program calls it or not; the linker leaves out what nothing uses.
  Generic code is compiled where it is used: each unit that uses `List<Token>`, or
  `max` for `int`, has its own copy, and the linker keeps one.

- clang is the only tool needed. The IR is written for the LLVM the clang on the
  machine has: `ptr` for every pointer from LLVM 15 on, `i8*` with casts before that.
  `HKL_LLVM_POINTERS=opaque` or `=typed` decides by hand.
- `HKL_CC` names another compiler that reads LLVM IR and C, for example
  `HKL_CC="zig cc"`.
- Targets are 64-bit. No target is written into the IR; clang builds for its own,
  or for what `--target` names:
  `hklc build --target x86_64-linux-musl file.hkl -o program`. The text after
  `--target` goes to the C compiler as it is (`-target ...`), so it is written the
  way that compiler wants it; it has to say `windows`, `linux` or `macos` (or
  `darwin`, `apple`, `mingw`) somewhere, which is how hkl knows the system. With it,
  `on_windows()` and `on_macos()` in the program, the C names given for one system
  (`as "write" windows "_write"`), the ending of the program and what it is linked
  with are those of that system, not of the machine the compiler runs on. The C
  compiler has to be able to build for it: `HKL_CC="zig cc"` can for every system
  from any one; clang alone needs the C library of the other system. `run` takes no
  `--target`. For the commands that only print code (`ir`, `emit-llvm`), the name of
  the system is enough: `hklc ir --target linux file.hkl`; that code has no C names
  for one processor.
- The generated code is the same for every processor of a system, except the C names
  given for one processor (`as "stat" macos x64 "stat$INODE64"`) and how a struct
  goes to C as a value (see "Structs as values"). A Linux program for x64 and one for
  arm64 that pass no struct to C as a value come from the same IR.
- On Windows a program carries its own copy of the C library, so it runs on any
  machine; that copy is about 108 KB, also for a program that does nothing. What the
  hkl code itself adds is small: about 1 KB for a program that prints one line, since
  everything that is not used is left out. `--shared-libc` uses the C library that is
  installed on the machine instead: about 10 KB, but the program then needs the
  Visual C++ runtime where it runs. On other systems the C library is always shared.

`float128` and `float256` are reserved names: the compiler rejects a program that uses
them, with a message that names the type. Whatever the code generator cannot compile
is an error of this kind, and `hklc check` reports it too (see "The compiler").

An index into an array, slice or list is checked; out of range stops the program with
exit code 101.

A `float16` is a `half` in LLVM, 2 bytes. It is only stored and moved as one: it is
converted by two functions of the runtime (`hkl_half_to_float`, `hkl_double_to_half`,
rounding to the nearest, ties to even), and computed with and compared as a `float32`,
which gives the same results. So a program needs nothing from a C compiler's library
for it. It is printed and written into a `format` text as a `float32` is.

Rules for values:

- `heap value` moves a value into its own allocation and gives a `heap<T>`:
  `heap<Node>? next = heap new Node(2, none);`. A `heap<T>` owns its allocation and frees
  it when it dies. Its fields and methods are used like those of `T`, `*boxed` reads or
  writes the value, and a reference to it can be used as a reference to `T`. This is how
  a `type` or `enum` contains itself.
- `*boxed` is a place, a part of the variable that holds `boxed`, as a field is (see
  "Borrow checking"). `*boxed = value` releases the value that was there. Changing it
  needs `boxed` to be `mut` or a `borrow`. Given without a mode where a call takes `ref`
  or `borrow` (`(*shape).grow()`, `look(*boxed)`), it is handed over as if the mode were
  written. Read without a mode, it is a copy: a value that owns a resource cannot be
  taken out (`Person p = *boxed;`, `keep(*boxed)`, `[*boxed]` are errors; use `deep`,
  `ref`, or move `boxed` itself), and a `for` loop over it needs a mode.
- `==` and `!=`: a type that implements the built-in interface `Equal`
  (`bool equal(ref self, ref Self other)`) decides for itself. Every other `type`, `enum`,
  tuple, array, `T?` and `T!` is compared part by part. `String` and `List` implement
  `Equal` and compare by content.
- `xs[a..b]` and `text[a..b]` are views; out-of-range bounds stop the program.
- `<`, `>`, `<=` and `>=` work on numbers and characters, and on every type that implements
  the built-in interface `Ordered` (`bool less(ref self, ref Self other)`). Text has it,
  ordered byte by byte. In generic code the operators need the bound `T: Ordered`.
- A module-level variable can have any starting value: `int limit = 10 * 2;`,
  `String name = new String("x");`. They get their values when the program starts, in the
  order they are declared, before `main` runs, and are released when `main` returns, the
  last one first. A module-level variable cannot be moved.

Rules for indexing and collections:

- `value[i]` on a `type` calls its `at` method, which must return a reference:
  `ref T at(ref self, copy int index)`. It is used for reading and for `value[i] = x`;
  there `x` is worked out first, and `at` is called after it, so `x` may change `value`.
  An `at` that gives a value is refused where `value[i]` or a `for` loop uses it.
- Through a generic `C`, `c[i] = x` and `(borrow c[i])` need a `C` whose elements can
  be changed in their places: one bound by `Contiguous` or `Associative`. A
  `Sequence` may be a `Set`, whose elements are found by what they are.
- `for (T x in ref value)` works on any `type` that has `len` and an `at` that takes
  a whole number, and on one whose `entries()` gives such a type.
- `for (T x in borrow value)` works on any `type` that has a method
  `T? next(borrow self)`: the loop takes values until `next` gives `none`. This is how
  something hands out values that it works out as it goes, or that it gives away.
  Each value belongs to the round of the loop it came in: it can be moved on, and is
  released at the end of the round otherwise. The thing that hands them out is changed
  by the loop, so it is passed with `borrow`, or made right there:
  `for (String word in new Words(text)) { ... }`.
- The loop variable and the names in a `switch by` arm are views: the collection or
  value keeps owning what they show. A loop variable written `ref T` or `borrow T` is a
  reference to the element in its place (see "Functions and blocks").
- An array passed where a slice is expected becomes a view of all its elements.

```
void from_parameter(ref str name, ref Point point) {
    show_all(ref [name]);              // a `str[1]`
    Point[2] both = [point, point];    // copies of the point
}
String text = new String("x");
show_all(ref [text]);                  // a view of `text` for the call
String[1] kept = [move text];          // written out: a move
```

- A part of an array, a repeated array or a tuple that is written as a name which
  refers to a value (a `ref` parameter, a loop variable) is the value, not the
  reference: `[name]` is a `str[1]`.
- Taking a value out of a reference that way copies it, so it is only possible for a
  value that owns nothing: `[text]` for a `ref String text` is an error ("a `String`
  cannot be taken out of a reference, because it owns a resource").
- A variable that owns something is put into an array or a tuple with `move` (or a
  copy with `deep`): `[text]` for a `String text` is an error that says so.
```
String text = new String("x");
show_all(ref [text, new String("y")]);   // `text` is shown; the made one is released after the call
change_all(borrow [move text]);           // error: the array is made here, and nobody keeps it
mut String[1] texts = [move text];
change_all(borrow texts);                 // fine
```

- `ref [...]` and `ref (...)` show the parts for the call without taking them:
  `ref [text]` is fine for a `String text` and for a `ref String text`. The variable
  keeps its value; what was made in the literal is released after the statement.
- `borrow [...]` is an error: the array is made right there, so what the call changes
  in it would be lost (see "Passing modes"). An array to change is kept in a variable.
- `(ref xs).len()` works on arrays and slices.
- A `ptr<T>` can be indexed inside `unsafe`: `data[i]`. There is no check.
- What a raw pointer leads to is not tracked. Writing through one does not release the old
  value, and `move data[i]` takes the value out without marking anything. This is what
  `List` is built on.
- `size_of::<T>()` gives the size of a `T` in bytes.
- `panic("message")` stops the program with exit code 101, and so does not come back
  (see "Functions and blocks"). It writes the message and,
  on a second line, where the `panic` is written:

  ```
  hkl: three is right out
    at game/rules.hkl:7:9
  ```

  The place is the file, the line and the column of the call. The file is named as
  the directory of the main file sees it, with `/` between its parts, so it is the
  same wherever the program is built. `assert(condition, message)` does the same
  when the condition does not hold.
- The place is a text that is made when the program is compiled and handed over only
  when the program stops, so it costs nothing while the program runs.
- A `panic` inside the standard library says what is wrong with how the library was
  used, and no place: the place inside the library would tell nothing more.
- There is no `unreachable` and no `todo`: both are `panic` with a message.

How it works:

- Generic code is compiled once per set of type arguments it is used with. `max(3, 9)` and
  `max(a_money, b_money)` become two functions; `Pair<int, bool>` and `Pair<bool, int>`
  become two struct types. Only what the program uses is generated.
- A method call on a generic parameter is resolved when the copy is generated, so it is a
  direct call with no lookup at run time.
- A value of a generic type `T` may own something, so it is moved wherever a value
  that owns something would be: returned, or used as the value of a block, it is gone
  afterwards, and a part of something else cannot be handed out that way. `copy x`, or
  a function declared `copy T name(...)`, copies instead; the function can then only
  be used with types that can be copied, which is checked where it is called.
- Generic arguments follow from the arguments of a call, or from the type a value is stored
  into (`Maybe<int> m = Maybe::Nothing;`), also when the call is the value of an
  `unsafe` block: `extern function<int32()>? f = unsafe { (ref lib).find_function("f"); };`.
  Where neither decides them, the compiler asks for them to be written out, as in
  `name::<int>(...)`.
- A `switch by` pattern never repeats generic arguments: `Maybe::Just value`, not
  `Maybe<int>::Just value`.
- A function with `dynamic<...>` parameters is compiled once per combination of variants,
  never in a general form. Inside a copy, a `switch by` on that parameter compiles to just
  the arm for its variant, without a test, and calls that pass the parameter on go straight
  to the matching copy. A caller that knows the variant (it writes `Shape::Circle(...)`, or
  holds a narrowed value) calls the copy directly; any other caller tests the tag once.
- The local form (`dynamic<Shape::Circle, Shape::Rect> x = s;`) is still compiled as a
  plain enum value, except that a local narrowed to one variant counts as known.
- Destructors: a variable whose type implements `Drop`, or contains such a type, is
  released at the end of its scope, and before `return`, `break`, `continue` and `?`.
  `move x` and `return x` hand the value on instead. A by-value parameter is released by
  the function that received it. Assigning to a variable releases its old value once the
  new one is worked out, right before it is stored.
- A call result that nobody takes is released right away.
- An element taken by value out of an array that is a temporary, as in
  `String first = make()[0];`, is moved out: the other elements are released right
  away.
- Temporaries: a value that owns something and is not stored in a variable (the result of
  a call, a deep copy, a value made only to be passed by reference) is released at the end
  of its statement, unless something took it over by value before that. So
  `look(ref make())`, `make().number()` and `switch by maybe() { ... }` release what they
  made. A temporary passed by value belongs to the callee from the call on: if a later
  argument leaves early with `?`, the temporary is still released.
- In a declaration, temporaries live to the end of the block, so
  `ref Res r = ref make();` and `str view = (ref text()).as_str();` stay valid.
- `x?` takes the value out of `x`, like a move, unless it can simply be copied.
- Leak check: with the environment variable `HKL_LEAK_CHECK` set, a program that ends
  with memory it allocated and never freed says so and exits with code 102. It counts what `heap`, `List` and
  `String` allocate, not what a program takes from C itself (`malloc` through `extern`).
- A part can be taken out of a temporary: `String name = make_person().name;` moves the
  name out and releases the rest of the person right away. This works through fields and
  tuple parts (`make_pair().0`, `make_outer().inner.name`, `maybe_person()?.name`).
  It is refused for a type with its own `drop`, which needs the whole value, and through
  a `heap<T>` or an array; store the value in a variable first in those cases.
- `main` may return `void`, a number (the exit code), or a `T!` (exit code 1 on error).
- `main` takes no parameters, or the arguments the program was started with:
  `int main(copy str[] args)`. `args[0]` is the name of the program.
- When `main` fails with one of the built-in errors, the message names it, as in
  "main returned the error NotFound".
- Unary `-` is checked like the other arithmetic: negating the smallest number of a type
  stops the program.

```
int q = 10 / zero;          // stops the program: division by zero
int8 r = -128 / minus_one;  // stops the program: the result does not fit
int8 s = -128 % minus_one;  // 0
int t = 1 << places;        // stops the program unless places is 0 to 63
```

- `+`, `-`, `*` and `-` in front of a whole number stop the program (exit code 101)
  when the result does not fit the type. `hklc build --release` and
  `hklc run --release` leave these checks out: the result then wraps around.
- `/` and `%` stop the program when the divisor is zero, and `/` when it divides the
  smallest number of a type by -1, whose result does not fit. These checks stay in a
  `--release` build: without them the result is not defined at all. The remainder of
  the smallest number divided by -1 is 0.
- `<<` and `>>` stop the program when the number of places is below 0, or as large as
  the number of bits of the type or larger, in every build. A number of places that is
  written out, or a constant, is checked when the program is compiled: "`<<` by 70
  places: a `int` has 64 bits, so it is shifted by 0 to 63".

How values are represented:

- Every variable, and every temporary that owns something, has a stack slot; plain
  intermediate values are SSA values. clang's optimiser turns the slots into registers.
- A `type` is a struct. An `enum` is a 32-bit tag followed by room for its largest
  variant. An enum with numbers is only its number, of its type of number, so it has
  the size and alignment of that number. `ref`, `borrow`, `ptr<T>` and `heap<T>` are
  pointers. `T?` is a flag and a value, `T!` a flag, a value and an error. A slice and
  a `str` are a pointer and a length. A function value is a pointer to what it
  captured and a pointer to its code.
- A `type` with `pack` or `align` is an LLVM struct of a part of no size that gives
  it its alignment and a packed struct of its fields, with the room between them that
  C has: `type Header pack 1 align 4 { uint8 tag; uint32 size; }` is
  `{ [0 x i32], <{ i8, i32, [3 x i8] }> }`. A field that may be where its type cannot
  be is loaded and stored with the alignment its place is known to have
  (`load i32, ptr %p, align 1`), and copied into a slot of its own where a pointer to
  it is needed, as by `==` or `format`.
- Memory from `malloc`, which `List`, `heap` and the runtime take, is aligned to 16
  bytes, and so is every other place a value is kept: an enum whose variants carry
  something aligned to 16 keeps it in room aligned to 16, and a task that is waited
  for by its handle keeps its result 16 bytes after the start of its block.
- hkl functions pass and return all of these by value.
- Across `extern "C"` numbers, `bool`, pointers, enums with numbers and
  `extern function<...>` values go by value; such an enum goes as its number. A struct
  of C goes as the calling convention of C says (see "Structs as values"): its bytes
  are read as the numbers of LLVM that clang uses for such a struct (`<2 x float>`,
  `{ i64, i32 }`, `[4 x float]`, `[2 x i64]`), or it goes as `byval` or as a pointer to
  a copy, and comes back in registers or through `sret`. Any other argument is handed
  to the C function as a pointer to a copy, and a result that is not one of these is
  written through a pointer passed in front of the other arguments: the hkl
  declaration `str name_of(copy int id)` is the C function
  `void name_of(hkl_str* out, int64_t id)`. A `ref T` parameter is a `T*` in C.
- An `extern function<...>` is a struct with one pointer in it, the address of the
  code; LLVM passes such a struct as the pointer, so it goes to and from C as it is.
  A call through it checks the address against null and calls it with the types of C:
  small whole numbers widened as C does, an enum whose variants are numbers as its
  number.
- A function declared `extern "C"` is compiled like any other function: a function of
  hkl that takes and gives numbers and pointers is already one that C can call. Its
  result, if it is a whole number smaller than 32 bits, is widened as C expects. With
  `as "name"` it gets a second name, an LLVM `alias`. One that takes or gives a struct
  of C gets another function beside it, `name.from_c`, which takes the structs as C
  passes them, calls it, and gives its result as C expects it: the export of a
  library, the name `as` gives, and the function as an `extern function<...>` are
  that one.
- A parameter of an `extern "C"` function may also be a plain function:
  `void walk(copy function<int(copy int, copy ptr<int>)> visit)`. It is a plain C
  function pointer. The argument has to be a function named right there, whose
  parameters and result are numbers and pointers; a closure or a variable that holds a
  function cannot go there, because C would not get what it captured. For anything
  new, `extern function<...>` is the type to use.
- A value that is zero as a whole (a `type`, an enum or an array that is not given)
  is set with `llvm.memset`, one step however big it is. A variable that is given a
  value on every path before it is used gets no code for its zero.
- Arithmetic on whole numbers uses LLVM's overflow-checking operations; `--release`
  generates the plain `add`, `sub` and `mul`, which wrap. Division, the remainder and
  shifts are compares and a jump to the runtime in every build, since LLVM's `sdiv`,
  `udiv`, `srem`, `urem`, `shl`, `lshr` and `ashr` are undefined or poison outside
  their range. `as` from a float to a whole number is `llvm.fptosi.sat` or
  `llvm.fptoui.sat`.
- The function of the runtime that stops the program is marked `cold` and `noinline`
  for LLVM. A check that may stop the program (an index, a `Checked` value, `panic`)
  is then a compare and a jump to a call at the end of the function, out of the way
  of the work, so the code that checks stays small enough to be put in line where it
  is used.
- A `Vector<T, N>` is the LLVM vector `<N x T>` inside a packed struct, behind a part
  of no size that aligns it as one lane: `{ [0 x i32], <{ <4 x float> }> }`. So it is
  not aligned as the whole vector, which memory from `malloc`, aligned for 16 bytes,
  and an element of a slice would not always be, and outside a packed type a lane is
  where its type needs it. A `bool` lane is an `i8` that is 0 or 1. A whole-number
  lane is checked by working out whether it fits, not with LLVM's overflow operations
  on vectors, which LLVM 12 cannot always compile; a mask is tested by reading its
  lanes as the bits of one number.
- `hklc build --debug` adds debug information to the IR: every function, the line of
  every statement, and every variable with its type.

The built-in declarations and the standard library are described under "Modules and packages".
`List` and `String` use `unsafe`, `ptr<T>` and the built-in functions for raw memory
(`hkl_mem_alloc`, `hkl_mem_realloc`, `hkl_mem_free`), the way Rust's standard library does.

## The compiler

The compiler, `hklc`, is written in hkl. A release has it for Windows, Linux and
macOS, each for x64 and arm64, together with the language server. The programs for
Linux carry their C library (musl) and run on every Linux. What is in a release needs
nothing installed to run, and clang to build programs. How the compiler itself is
built and tested is described in `CONTRIBUTING.md`.

- **Stages.** Reading the files of a program and linking them into one module (which
  gives every declaration in a namespace, and every name that more than one file
  declares, a name of its own that ends in the file and the namespaces, such as
  `area__m3__shapes__geo`, and puts the declarations of each `namespace` among the
  others), working out the constants that `compile` functions give, by running them on
  a copy of the program that is checked first (see "Compile-time functions"), name
  resolution, putting in constants, aliases, `format` and `auto`, the type checker, the
  borrow checker, and code generation to LLVM IR, which clang compiles. A program
  relies on the C library and nothing else; the runtime is written in hkl, in
  `std/builtin.hkl`. Checking is done for the whole program at once; only compiling
  is done unit by unit.
- **Units.** Every file and every `namespace` block is a unit, named after its
  package, the path of its module in the package and its namespaces:
  `app.geometry.shapes`, `app.geometry.shapes$geo`, `std.list`. The package's name is
  what `name = "..."` in its `hkl.toml` says, else the name of its directory; two
  packages of one program with the same name get `_2`, `_3`, ... in the order they
  are found. In the generated code, a declaration is named after its unit and its
  name as written (`hkl_f_app.geometry.shapes$geo.area`), so the name never depends on
  what other files declare; the built-in declarations, the `main` of the program and
  C functions keep their names. The start of the program (the C `main`, and what gives
  the module-level variables their values and releases them) is a unit of its own,
  `program`.
- **What a unit holds.** Those of its own functions, methods (those of an `extend`
  block belong to the unit of the block), closures and tasks that the program uses,
  and its module-level variables, each with a function that gives it its value. A
  function is used when `main` calls it, or something that `main` calls, a function
  that gives a module-level variable its value, or the runtime; also when C calls it
  by a name of its own (`as "name"`, the exports of a library); a function that
  nothing uses is checked but not compiled, so a program that uses a few functions of
  a large library is not given all of them. A constant is no variable: its value is
  put in wherever it is used. The types it uses, the texts written in it, and the
  generic code, interface tables and functions that release, copy and compare values
  that it uses are in it too: such shared code is in every unit that uses it
  (`linkonce_odr`, with a comdat where the object files have them), and the linker
  keeps one copy. What another unit declares is only declared. So the IR of a unit
  depends on its own source, on the declarations it uses from others, and on which of
  its functions the program uses: changing the body of a function in one file changes
  no other unit, unless that unit uses generic code of the file, or the change makes
  the program use other functions of it.
- **The cache.** The object file of a unit is kept in a cache under a key made from
  the unit's IR, the options that change what clang makes of it (`--release`, the
  target, the form of pointers, the sanitizer, the command that starts clang) and what
  `clang --version` says. The same IR always gives the same object, so nothing else
  has to be tracked, and an object of the cache is never out of date. Only the units
  that the cache does not have are compiled, as many at a time as the machine has
  processors; then all objects are linked. The cache is a directory of the user's,
  shared by every program, so the units of the standard library are compiled once on
  a machine: what `HKL_CACHE` names, else `%LOCALAPPDATA%\hkl\cache` on Windows and
  `$XDG_CACHE_HOME/hkl` or `~/.cache/hkl` elsewhere. An object is written under a
  name of its own and then renamed, so compilers that run at the same time never see
  half of one. The cache also remembers what clang says about its version (under the
  path and size of its program) and which linker it starts with which words, so a
  build that finds everything in the cache does not start clang at all (unless C
  files of `[link]` are compiled along); if the remembered linker fails, clang links
  instead, and it is asked again the next time.
  The icon of a program for Windows is compiled into a resource (by `llvm-rc` from
  beside clang, or by `zig rc` when `HKL_CC` is zig) and kept in the cache under a key
  made from the icon's bytes, so the remembered linker command changes exactly when
  the icon does.
  The packages taken with git are kept in `git` in the cache: `git/repos` has a bare
  repository for each address, with its tags, and `git/checkouts/<commit>/<name>` each
  version that was taken, named after the repository. A version is checked out under
  a name of its own and then renamed, as an object is.
  The cache also keeps what the type checker and the borrow checker found out about
  each file (`<key>.checked`), so that what did not change is not checked again. Its
  key is made from the compiler itself (the digest of its own program file), the
  target, the file's place among the files of the program and the outline of the
  whole program: every file, by the name of the file that was read for the target
  (`raw.linux-x64.hkl`, not `raw`), without the bodies of its functions and methods, with
  every declaration, import, type, interface (with its bodies, which `auto` copies),
  module-level variable and constant, the values that `compile` functions gave the
  constants, what the files embed, and the packages they
  belong to. In it, every function, `extend` block and interface is kept with the
  digest of its own text, so that a change in the body of one function checks only
  that one again, and a change of a declaration anywhere checks everything again.
  The passes over the whole program run on every build, over what is kept and what
  is checked anew: which generic functions copy their parameters, what routines and
  the bodies of `invoke for` get to, and what every call may change. The borrows of a
  function also depend on other bodies: what a call may change (a `drop` or an
  operator of a type of the program may change a module-level variable) and which
  generic parameters a callee makes `heap` values of an interface of. Every such answer
  is kept with the function, which is checked again when an answer is different now.
  The types of the expressions are not kept: the code generator checks a body again
  when it generates it. With `HKL_CACHE_VERIFY` set to anything but `0`, every program
  is checked anew and also with the cache in three ways (as the cache has it, with the
  main file checked anew, and with only the main file from the cache), and a message
  or generated code that differs is an error.
  Nothing is ever removed from the cache by itself: `hklc cache clear` empties it of
  compiled units and checked files, and leaves the packages taken with git, so that a
  program with a lock still builds without the network.
- **Libraries.** For a package that `hkl.toml` makes a library, `build [-o library]`
  makes the library (see "Libraries"), and `--header` writes its C header beside it.
  A library is compiled as one text, without the cache of units, as a `--release`
  build is: the C compiler is started once for the library (and once for each C
  file of a static one), and a static library is put together by `llvm-lib` (on
  Windows) or `llvm-ar` from beside clang, by `zig ar` when zig builds, or by the
  system's `ar`. When a program is linked, its objects come before the libraries
  that `[link]` names.
- **Commands.** `hklc new <name>` makes a package in a new directory, with a program
  that runs (see "Modules and packages"). `check`, `emit-llvm`, `build [-o exe]`,
  `run`, with `--release`,
  `--debug`, `--shared-libc`, `--keep-llvm`, `--sanitize address` or `thread` (see
  "The sanitizer" below) and `--target <system>`. `--no-cache` checks and compiles
  every unit and leaves the cache alone, and so does the environment variable
  `HKL_NO_CACHE` set to anything but `0`; `--verbose` says of every unit whether it
  was compiled or came from the cache, how many declarations were checked and how many came from the
  cache, and how long the steps took, and names the packages that have a
  version: the main package, and each package taken with git with its address and
  commit. `hklc import <package>` adds a package taken with git to `hkl.toml`, a
  common package of Hyper-Kepler-Language by its name (or one of the place
  `HKL_COMMON` names) or another with `git:<address>`, and `hklc update [name]` takes
  newer versions of the packages taken with git (see "Modules and packages").
  `hklc check --all-targets <file>` checks the program once for each target hkl
  knows, as `check --target` would: windows-x64, windows-arm64, linux-x64,
  linux-arm64, macos-x64 and macos-arm64, so that the branches of `when` and the
  files of modules for other targets are checked on any machine. It links nothing
  and needs no C compiler. Every message has the target in front, `for linux-arm64:
  main.hkl:15:25: error: ...`, and so has the line of each target that is fine, `for
  windows-x64: main.hkl: ok, 2 declarations`; at the end it says which targets
  failed, "main.hkl fails for 2 of the 6 targets: linux-x64 and linux-arm64", and
  exits with 1 if any did. It is only for `check`, and not given with `--target`.
  The cache of checked units keeps what it finds for each target apart, as for
  `--target`. Every message of the compiler is an
  error, a warning or an info. An error stops `check` and a build; a warning says that
  something is likely not meant, and an info says what the compiler did where the
  program left it open, like a value that is not given and is zero. Neither stops
  anything. All three are printed the same way, `file:line:column: info: ...` with the
  line of the source below. `--no-info` leaves the infos out. `hklc cache` says where
  the cache is, how many compiled units and checked files it holds and how big they
  are; `hklc cache clear` empties it. A `--debug` build compiles the whole program as one
  text, as its debug information belongs to the whole program, and does not use the
  cache. A `--release`
  build is made of units, as a plain build is, and compiled with `-O2`; where the
  linker can (lld, which comes with clang, `zig cc` except for macOS, and the linker
  of macOS), the units are LLVM bitcode, which the linker optimises together with
  ThinLTO, so that a call from one unit into another is put in line too, on every
  processor; it keeps what it made in the cache (in `lto`), and a unit that did not
  change is not optimised again. Without such a linker, each unit is optimised on its
  own. A release build checks no overflow either way. `check` and `test` also ask
  the code generator about every function of the package of the main file, and say
  what it cannot compile: such a function is a mistake whether or not the
  program at hand uses it, while a build only compiles what the program uses. The
  functions of another package are asked about where that package is checked. Each
  stage
  can also print its result in a fixed form: `tokens`, `tree`, `linked`, `resolved`,
  `expanded`, `typed`, `borrowed`, `ir`. `ir` prints the whole program as one text
  that clang can compile by itself;
  `hklc ir --units <dir> file.hkl` writes the text of every unit into `<dir>`, one
  `.ll` file per unit, the way a build compiles them.
- `hklc test [file or directory]` finds the files of tests, builds them and runs every
  test as a program of its own; see "Tests".
- **The sanitizer.** `build`, `run` and `test` take `--sanitize address`: the program
  is built with AddressSanitizer of clang, which stops it with a report where it
  reads or writes memory that was freed, memory outside what was allocated, or the
  stack of a function that returned. `--sanitize thread` builds it with
  ThreadSanitizer instead, which reports two tasks that use the same memory at the
  same time, one of them writing, on Linux and macOS (clang has no ThreadSanitizer
  for Windows, and there it is refused). Safe hkl never does either: the sanitizer
  finds out where the compiler, its runtime or `unsafe` code does. Every function the
  compiler generates is marked for the sanitizer, and clang is told `-fsanitize=` with
  its name for every unit and for linking; the cache keeps such objects apart from
  the others.
  - With `--release`, each unit is optimised on its own, without ThinLTO: the checks
    go in where a unit is compiled. `--debug` gives the line of every place in a
    report, and puts nothing in line, so a reference to the stack of a function that
    returned is found also where the function would have been put in line.
  - For AddressSanitizer, the leak check of LeakSanitizer is off, since the
    program's own (`HKL_LEAK_CHECK`) counts what hkl allocates on every system, and a
    program that stops with `panic` leaves what it holds on purpose; a reference to
    the stack of a function that returned is looked for. `ASAN_OPTIONS` changes both.
    The program asks for these settings itself; on Windows, where the runtime does
    not ask it, `run` and `test` put them into `ASAN_OPTIONS` if that says nothing.
  - On Windows the runtime is a DLL of clang's (`clang_rt.asan_dynamic-x86_64.dll`),
    which the build puts beside the program, so that it runs from where it is.
  - A library is built with the sanitizer too; the program that uses it must then be
    built with it as well.
  - With `--target`, or with zig as the C compiler (`HKL_CC`), it is refused: the
    runtime comes with clang, for the system clang runs on, and zig has none.
  - One sanitizer at a time: the word after `--sanitize` names it, so that others
    can follow.
- `hklc doc std -o <directory>` writes the reference of the standard library, and
  `hklc doc <file or directory> -o <directory>` that of a file or of every file below
  a directory: a Markdown page for each module and an `index.md`. A page has the
  comment the file starts with and, for every `public` declaration, its name, the
  comment right above it and the line that declares it; a type, an enum and an
  interface are shown whole, without what is private. So what is said about a
  declaration is written once, in the source. Without `-o` the pages go to `doc`.
  The text is read line by line: it finds the declarations of a file that is
  written the usual way, one declaration a line with `public` first.
- `hklc bind <header.h>` makes a package of hkl from the header of a C library: the
  raw layer `raw.hkl`, made anew on every run, and a start of the safe layer
  `lib.hkl` that is written by hand. See "Binding a C library".
- **The standard library** is part of the compiler (`embed`); if `HKL_STD` names a
  directory, it is read from there instead.
- **The language server** for editors is written in hkl too, on top of the
  compiler's own stages. It hands every message to the editor at its level: an
  error, a warning, or an info as "information". It checks for the machine it runs
  on: a branch of `when` that is not taken there shows its syntax errors and nothing
  else, and hover in it shows no types. Its declarations are still highlighted, found
  by going to a definition and shown by hover, as the scan of the tokens finds them.
