# 0x140BCE8D0

Loads GFSDK_Aftermath_Lib.x64.dll into the caller's HMODULE slot: converts the UTF-8 name to wide text with MultiByteToWideChar (CP_UTF8, cchWideChar 0x3FFFFFFF) into a constant-size `_alloca` buffer (sizeof the literal times sizeof(wchar_t), which gives the two stack probes and the 0x40 drop), then LoadLibraryW. On failure it returns GetLastError(); on success it stores the module and returns the .rdata int at 0x14165C98C (0), which has to stay an extern const so it is loaded rather than folded. Names the unnamed import slot 0x1415DCAC8 as MultiByteToWideChar.
