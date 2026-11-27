# `fmtlog_impl`
<small>Defined in `fmtio_impl.h`</small>

## `void fmtlog_impl(const std::string& fmt, log_level level, const hedgehog& cont, std::ostream& log, const std::unordered_map<log_level, std::string>& level_to_str);`
Formats `cont` according to the format string `fmt`, adds time and priority, and writes the log entry to `log`.

### Parameters
**`fmt`** - the format string. For details, please refer to `fmtstr.md`.  
**`level`** - the priority of the log entry.  
**`cont`** - the `hedgehog` with elements to be formatted.  
**`log`** - the output stream to be written.  
**`level_to_str`** - the map from `log_level` to `std::string` to be used.

### Return value
(none)

### Complexity
Linear.

---

# `fmtlog_plain`
<small>Defined in `fmtio_impl.h`</small>

## `void fmtlog_plain(const std::string& fmt, log_level level, const hedgehog& cont = {}, std::ostream& log = default_log_plain);`
Formats `cont` according to the format string `fmt`, adds time and priority, and writes the plain log entry to `log`.

### Parameters
**`fmt`** - the format string. For details, please refer to `fmtstr.md`.  
**`level`** - the priority of the log entry.  
**`cont`** - the `hedgehog` with elements to be formatted.  
**`log`** - the output stream to be written.

### Return value
(none)

### Complexity
Linear.

---

# `fmtlog_rich`
<small>Defined in `fmtio_impl.h`</small>

## `void fmtlog_rich(const std::string& fmt, log_level level, const hedgehog& cont = {}, std::ostream& log = default_log_rich);`
Formats `cont` according to the format string `fmt`, adds time and priority, and writes the rich log entry to `log`.

### Parameters
**`fmt`** - the format string. For details, please refer to `fmtstr.md`.  
**`level`** - the priority of the log entry.  
**`cont`** - the `hedgehog` with elements to be formatted.  
**`log`** - the output stream to be written.

### Return value
(none)

### Complexity
Linear.

---

# `fmtlog_both`
<small>Defined in `fmtio_impl.h`</small>

## `void fmtlog_both(const std::string& fmt, log_level level, const hedgehog& cont = {}, std::ostream& log_plain = default_log_plain, std::ostream& log_rich = default_log_rich);`
Formats `cont` according to the format string `fmt`, adds time and priority, and writes both the plain and the rich log entries to `log_plain` and `log_rich` respectively.

### Parameters
**`fmt`** - the format string. For details, please refer to `fmtstr.md`.  
**`level`** - the priority of the log entries.  
**`cont`** - the `hedgehog` with elements to be formatted.  
**`log_plain`** - the output stream to which the plain log entry is written.  
**`log_rich`** - the output stream to which the rich log entry is written.

### Return value
(none)

### Complexity
Linear.