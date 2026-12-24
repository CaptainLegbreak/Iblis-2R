
## 2r-8hpw (claude), 2026-12-12 22:01:23

# Microsoft runtime (libucrt), not game code

This is the runtime's per-thread locale refresh: compare the cached pointer with the global one, test the thread's
own-locale flag (+0x3A8) against `__globallocalestatus`, and call `__acrt_update_thread_locale_data` or
`__acrt_update_thread_multibyte_data` (the brief already names both as runtime). It sits among the runtime functions
at the end of .text and belongs on the library list; library_identity.py did not catch it.
