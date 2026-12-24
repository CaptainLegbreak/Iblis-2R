
## 2r-8hy5 (claude), 2026-12-14 00:21:44

# 0x1414A30E0
Builds a temporary string of `[this+0x64]` spaces with the runtime's std::string(count, ch)
constructor (0x1413C1270, a library function), assigns it to the string at this+0x40 through
sub_140B47040(dst, data, size), then frees the temporary (sub_140752EC0 when capacity >= 0x10).
Not attempted: the unit needs the runtime's own std::string(size_t, char) symbol, and this tree's
compile has no standard headers to declare it under the library's mangled name.
