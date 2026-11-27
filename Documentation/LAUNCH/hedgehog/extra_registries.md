# `extra_registries`
<small>Defined in `hedgehog_impl.h`</small>

## `enum class extra_registries : unsigned char;`
`extra_registries` specifies the extra preset(s) to be registered by default.

### Enumerations
|Enumeration|Value|
|---|---|
|`basic`|`0b00000001`|
|`escseq_extra`|`0b00000010`|
|`leisure_extra`|`0b10000000`|

### Note
`extra_registries` is not a [`BitmaskType`](https://en.cppreference.com/w/cpp/named_req/BitmaskType "link to en.cppreference.com").