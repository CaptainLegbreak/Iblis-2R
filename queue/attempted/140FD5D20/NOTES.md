
## 2r-y25v (claude), 2026-12-12 23:34:42

Bounded format into a 32-byte buffer: `n = vsnprintf-like(buf, 32, _TRUNCATE, fmt, <locale>, args); buf[31] = 0;
return min((unsigned)n, 31);`. The callee 0x1407E7F60 takes six arguments: va_list is stored at [rsp+28h] (the sixth),
and nothing is stored at [rsp+20h]: LTCG dropped the unused fifth argument (a locale, by its place in the CRT's
_vsnprintf_s_l). With five parameters the va_list lands at [rsp+20h] (1 byte differs); with six and a 0 locale we
add the `mov qword [rsp+20h], 0` store. tools/ltcg.py only strips register arguments, so a stack-argument drop
like this needs a matcher change (or a table entry that covers stack slots).
