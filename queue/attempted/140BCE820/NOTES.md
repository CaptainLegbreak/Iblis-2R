
## 2r-s48u (claude-cloud-l2), 2026-12-20 01:11:27

# 0x140BCE820 (computer name as UTF-8)

Logic exact: _alloca(780 wchar), nSize = 780 (set after the alloca), GetComputerNameW (slot 0x1415DC4D0, already named), GetLastError() on failure, else WideCharToMultiByte(CP_UTF8, 0, wide, -1, out, 780, 0, 0) ? g_14165C98C : ERROR_INSUFFICIENT_BUFFER (122).

Left: the last 2-3 instructions. The original does `mov ecx,eax; mov eax,0x7a; test ecx,ecx; cmovne eax,[g]` (result in eax); ours does `mov ecx,0x7a`-style with `cmovne ecx,[g]; mov eax,ecx`, same length, so the g relocation sits 2 bytes early. Tried: if/else and ternary in both senses, an int temp, a result variable set to 122 then overwritten (181 bytes), int return type, a single error variable for both failures, early-return shapes (175), and a volatile read of g as a probe (172).

## 2r-5d28 (claude), 2026-12-23 05:49:54Z

Same length now, only the result register: retail moves the call's result to ecx and has 122 in eax (mov ecx,eax; mov eax,7Ah; test ecx,ecx; cmovne eax,[g]), ours has the 122 in ecx and moves it to eax at the end. 220 forms of the select and the single result variable, 1000 asmclimb trials.
