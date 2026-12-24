
## 2r-cl1 (claude), 2026-12-11 18:16:42

D2R rewrite: two thread-safe function-local statics (_Init_thread_header/footer on g_141FA5400/g_141FA5430, an InitializeCriticalSection-style import + atexit, a 0x100-entry table at g_141FA5448) before the GUID/version formatting; needs the static-local guard pattern reproduced
