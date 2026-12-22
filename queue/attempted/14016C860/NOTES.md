
## 2r-cx7a (claude), 2026-12-22 08:24:42Z

Closes the UI switcher and sets two flags. The original keeps g_141EF6918 in r9 across the call to 0x1400A03E0, which only link-time register knowledge allows; the plain unit loads it again after the call (3 bytes shorter). Rest equal.
