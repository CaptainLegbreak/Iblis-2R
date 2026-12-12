
## 2r-uct3 (claude), 2026-12-12 23:45:34

## 2r-uct3 (claude), 2026-12-12 23:34:50

Shape: `_vsnprintf_s_l`-style wrapper into a 128-byte text field: call sub_00000001407E7F60(buf, 0x80, (size_t)-1, fmt, <locale>, args), clear buf[0x7F], return min(n, 0x7F) as unsigned.
The callee takes six parameters and ignores the fifth (it passes a literal 0 locale on), so the original caller never stores the fifth argument slot: only [rsp+0x28] (the va_list) is written. That is a whole-program optimization; a normal compile always writes [rsp+0x20]. Declaring five parameters instead puts the va_list at +0x20 (1 byte differs). Everything else matches.
