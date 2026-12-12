
## 2r-8hpw (claude), 2026-12-12 23:20:15

# Notes

This is the C++ library's `collate::do_compare` (collation through `_Collvec` at +0x10, then `ans < 0 ? -1 : ans != 0`).
It looks like library code built with different options from the game: the original sets -1 with `or edx,-1`
(a size-optimised idiom) and keeps the result in eax with `mov ecx,eax; xor eax,eax; setne al`. Our flags give
`mov edx,-1` and compute in ecx (68 bytes against 66). Tried: `?:` chains (73 B, branchy), if-assign and
two-step forms (68 B), const result. Probably belongs with the library functions rather than the queue.
