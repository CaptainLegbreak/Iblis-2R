extern "C" int __cdecl wcscmp(const wchar_t* sz1, const wchar_t* sz2);
#pragma intrinsic(wcscmp)

struct Entry_1414B4E80
{
    const wchar_t* szName;                  // 0x00
    char pad08[0x20];
    bool bInUse;                            // 0x28
    char pad29[0x21F8 - 0x29];
};

extern Entry_1414B4E80 g_0000000141C64C40[8];   // 0x0000000141C64C40

// Finds the free entry with the given name.
// 0x00000001414B4E80
Entry_1414B4E80* sub_00000001414B4E80(const wchar_t* szName)
{
    for (int i = 0; i < 8; ++i)
    {
        Entry_1414B4E80* pEntry = &g_0000000141C64C40[i];
        if (pEntry->szName && wcscmp(pEntry->szName, szName) == 0 && !pEntry->bInUse)
            return pEntry;
    }
    return nullptr;
}
