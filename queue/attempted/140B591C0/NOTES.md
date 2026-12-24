
## 2r-l7c7 (claude-cloud7), 2026-12-21 23:08:04Z

# 0x140B591C0 (2r-l7c7, 2026-12-21)

Registry read with UTF-8 names: MultiByteToWideChar the subkey into wchar_t[260] (GetLastError on failure), RegOpenKeyExW(hKey, sub, 0, KEY_READ|KEY_WOW64_64KEY = 0x20219, &h), size the value name (MultiByteToWideChar with no buffer; GetLastError on failure), convert it into a blz wide buffer with 0x80 inline characters (constructed with its length: allocate n*2 aligned 16 when n > 0x80, zero-fill, set size), *pcbData = cbData, RegQueryValueExW(h, name, NULL, pType, pData, pcbData), free the buffer when owned, RegCloseKey(h). The fourth parameter (r9) is never read. The three unnamed import slots are RegOpenKeyExW, RegQueryValueExW and RegCloseKey (from the arguments: 0x20219 access mask, NULL reserved, single-handle close).

Left (501 vs 537 bytes): the original keeps the buffer's `pData = nullptr` after the free (zero kept in r12 across the call, so r12 is saved), and keeps the length in both rdi and rbx and the value name in rsi. Our compiler drops the dead null store, so it needs fewer callee-saved registers and a smaller frame (0x380 vs 0x390). Didn't find a source form that keeps that store without a volatile hack.
