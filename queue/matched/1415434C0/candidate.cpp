extern "C" int __cdecl wcscmp(const wchar_t* sz1, const wchar_t* sz2);
#pragma intrinsic(wcscmp)

struct Entry_1415434C0
{
    const wchar_t* szName;                  // 0x00
    char pad08[0x20];
    bool bInUse;                            // 0x28
    char pad29[0x21F8 - 0x29];
};

extern Entry_1415434C0 g_0000000141D53E40[8];   // 0x0000000141D53E40

// Finds the free entry with the given name.
// 0x00000001415434C0
Entry_1415434C0* sub_00000001415434C0(const wchar_t* szName)
{
    for (int i = 0; i < 8; ++i)
    {
        Entry_1415434C0* pEntry = &g_0000000141D53E40[i];
        if (pEntry->szName && wcscmp(pEntry->szName, szName) == 0 && !pEntry->bInUse)
            return pEntry;
    }
    return nullptr;
}
