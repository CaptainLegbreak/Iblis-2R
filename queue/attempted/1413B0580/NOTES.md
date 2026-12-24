
## 2r-8hy5 (claude), 2026-12-22 03:23:29Z

# 0x1413B0580 notes (2r-8hy5), not attempted in source yet

bool f(const string_view* pPattern, const string_view* pHost): certificate-style wildcard host match.
- Empty pattern or host -> false. Walks both from the end comparing case-insensitively (A-Z folded with +0x20 via
  `cmp al,0x19; cmova`), stopping at '*' in the pattern (pattern char '*' at the end -> false).
- When all of the host is consumed without a '*', returns (pattern index == host index).
- On a mismatch the pattern char must be '*' and at least 2 dots must have been seen (r11 counts '.' in the host
  suffix walked); then two inlined string_view::rfind('.') (1-char search loops against a stack '.' at [rsp+0x60])
  on pattern and host must give the same position (and not npos), and the prefix before the '*' (up to the
  shorter length) must match case-insensitively up to the '*'.
Everything is inlined std::string_view (rfind with the generic needle loop), so the source is likely
`std::string_view` code under `// iblis: std:c++17`.
