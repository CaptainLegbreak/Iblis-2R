
## 2r-w2zu (claude), 2026-12-12 22:20:17

This is the Microsoft UCRT wcscmp (0x1415A3F10 sits in the 0x141540000-0x1415AFFFF runtime range): `while (!(ret = *src - *dst) && *dst) ++src, ++dst; return (-ret < 0) - (ret < 0);`.
Built with the runtime's own flags: the compiled shape is right but the register choice differs (ours keeps src in r8, the original keeps it in rcx). Not a game target.

## 2r-t05a (claude), 2026-12-16 14:06:54

Confirmed Microsoft UCRT `wcscmp` from `libucrt.lib`, sitting directly between `0x1415A3EF0` (`libucrt.lib _ltoa_s`) and `0x1415A3F48` (`libucrt.lib __mbrtoc32_utf8`) in `build/library_functions.json`.
The exact UCRT source (`int ret = 0; while ((ret = *(unsigned short*)src - *(unsigned short*)dst) == 0 && *dst) { ++src; ++dst; } return ((-ret) < 0) - (ret < 0);`) compiles under VS2019 16.9 `/O2 /Gy /GS` to 54 B (vs 53 B): cl 19.28 moves `rcx` to `r8` (using `eax` for `ret` and `ecx` for `*dst`, adding a `mov eax, ecx` before `ret`) and schedules `movzx ecx, [rdx+2]` before `add rdx, 2`, whereas prebuilt `libucrt.lib` keeps `src` in `rcx`, `*dst` in `eax`, `ret` in `r8d`, and does `add rdx, 2; movzx eax, [rdx]`. Library code not compiled with the game's cl 19.28 unit flags; recommend adding to `library_functions.json` / excluding as middleware.
