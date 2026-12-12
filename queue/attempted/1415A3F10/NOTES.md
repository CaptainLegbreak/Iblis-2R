
## 2r-w2zu (claude), 2026-12-12 22:20:17

This is the Microsoft UCRT wcscmp (0x1415A3F10 sits in the 0x141540000-0x1415AFFFF runtime range): `while (!(ret = *src - *dst) && *dst) ++src, ++dst; return (-ret < 0) - (ret < 0);`.
Built with the runtime's own flags: the compiled shape is right but the register choice differs (ours keeps src in r8, the original keeps it in rcx). Not a game target.
