[English](README.md) | [Русский](README.ru.md)

# `bys::is_same`

Implement `bys::is_same<T, U>` and `bys::is_same_v<T, U>` in [include/bys/is_same.hpp](include/bys/is_same.hpp).

Both report at compile time whether `T` and `U` are identical types. A type alias denotes the same type. Differences in `const`, `volatile`, or reference qualifiers do matter.

`is_same<T, U>` exposes the interface of a boolean constant. Its result is available as `::value`, through implicit conversion to `bool`, and by calling the object.

## Build and run tests

```sh
./bys test is_same
```
