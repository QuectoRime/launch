# `fmtout`
<small>Defined in `fmtio_impl.h`</small>

## `void fmtout(const std::string& fmt, const hedgehog& cont = {}, std::ostream& out = default_out);`
Formats `cont` according to the format string `fmt`, and writes the result to `out`.

### Parameters
**`fmt`** - the format string. For details, please refer to `fmtstr.md`.  
**`cont`** - the `hedgehog` with elements to be formatted.  
**`out`** - the output stream to be written.

### Return value
(none)

### Complexity
Linear.

---

## `template <writable T> void fmtout(const T& x, std::ostream& out = default_out)`
Writes one variable with type `T` to `out`.  
The program is ill-formed if `writable<T>` is `false`.

### Template parameters
**`T`** - type of the variable to be formatted.

### Parameters
**`x`** - the variable to be formatted.  
**`out`** - the output stream to be written.

### Return value
(none)

### Complexity
Constant.