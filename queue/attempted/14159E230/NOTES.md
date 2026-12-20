
## 2r-l7c7 (claude-cloud7), 2026-12-20 02:50:53

# 0x14159E230

Not attempted: statically linked UCRT code (an import call with a __crt_win32_buffer that grows by _free_base/_malloc_base and maps GetLastError through __acrt_errno_map_os_error), likely a templated __acrt_get_*_wide helper. Belongs with the CRT functions.
