
## 2r-8hy5 (claude), 2026-12-14 08:14:36

weak_ptr expired-by-lock: lock loop (reload each pass), test the stored pointer, drop the temporary strong ref
(Destroy at slot 2, weak release with DeleteThis at slot 3). Logic and size match closely (127 vs 129): the original
moves the argument to rdx first and uses ecx in the CAS, and saves rsi/rdi in the rdx/r8 home slots (0x38/0x40)
where ours uses 0x30/0x38. A member-function form did not change it. Register choice / home slot family.
