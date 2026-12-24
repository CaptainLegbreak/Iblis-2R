extern int g_0000000141C814A4;   // 0x0000000141C814A4
extern void** g_0000000141D26558;   // 0x0000000141D26558
// iblis: differs the list's storage is read here as an array of pointers
extern unsigned long long g_0000000141D26560;   // 0x0000000141D26560
// iblis: differs the list's count is compared here as a 64-bit size
extern void** g_0000000141D26598;   // 0x0000000141D26598
// iblis: differs the list's storage is read here as an array of pointers
extern unsigned long long g_0000000141D265A0;   // 0x0000000141D265A0
// iblis: differs the list's count is compared here as a 64-bit size

struct Entry_14047DE50
{
    char aUnk00[0x10];
    char szName[1];                         // 0x10
};

inline unsigned long long GetCount_14047DE50(int nMode)
{
    return !nMode ? g_0000000141D26560 : g_0000000141D265A0;
}

inline void* GetEntry_14047DE50(int nMode, unsigned long long nIndex)
{
    void** pEntries = !nMode ? g_0000000141D26558 : g_0000000141D26598;
    return pEntries[nIndex];
}

inline bool NameEquals_14047DE50(const char* szFirst, const char* szSecond)
{
    int c1 = (unsigned char)*szFirst++;
    int c2 = (unsigned char)*szSecond++;
    while (c1)
    {
        if (c1 != c2)
            return false;
        c1 = (unsigned char)*szFirst++;
        c2 = (unsigned char)*szSecond++;
    }
    return c1 == c2;
}

struct Key_14047DE50
{
    int nMode;
    unsigned long long nIndex;
};

struct OptionalKey_14047DE50
{
    Key_14047DE50 tValue;
    bool bHasValue;
};

// Finds the entry named szName in the current mode's list and returns its mode and index, if any.
// 0x000000014047DE50
OptionalKey_14047DE50 sub_000000014047DE50(const char* szName)
{
    OptionalKey_14047DE50 tResult;
    tResult.bHasValue = false;
    int nMode = g_0000000141C814A4 != 1;
    unsigned long long nCount = g_0000000141C814A4 == 1 ? g_0000000141D26560 : g_0000000141D265A0;
    for (unsigned long long i = 0; i < nCount; ++i)
    {
        Entry_14047DE50* pEntry = nullptr;
        if (GetCount_14047DE50(nMode) > i)
        {
            if (void* p = GetEntry_14047DE50(nMode, i))
                pEntry = (Entry_14047DE50*)p;
        }
        if (NameEquals_14047DE50(pEntry->szName, szName))
        {
            Key_14047DE50 tKey;
            tKey.nMode = nMode;
            tKey.nIndex = i;
            tResult.tValue = tKey;
            tResult.bHasValue = true;
            break;
        }
    }
    return tResult;
}
