extern int g_0000000141D706B0;   // 0x0000000141D706B0
extern void** g_0000000141E157D8;   // 0x0000000141E157D8
// iblis: differs the list's storage is read here as an array of pointers
extern unsigned long long g_0000000141E157E0;   // 0x0000000141E157E0
// iblis: differs the list's count is compared here as a 64-bit size
extern void** g_0000000141E15818;   // 0x0000000141E15818
// iblis: differs the list's storage is read here as an array of pointers
extern unsigned long long g_0000000141E15820;   // 0x0000000141E15820
// iblis: differs the list's count is compared here as a 64-bit size

struct Entry_1404CA280
{
    char aUnk00[0x10];
    char szName[1];                         // 0x10
};

inline unsigned long long GetCount_1404CA280(int nMode)
{
    return !nMode ? g_0000000141E157E0 : g_0000000141E15820;
}

inline void* GetEntry_1404CA280(int nMode, unsigned long long nIndex)
{
    void** pEntries = !nMode ? g_0000000141E157D8 : g_0000000141E15818;
    return pEntries[nIndex];
}

inline bool NameEquals_1404CA280(const char* szFirst, const char* szSecond)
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

struct Key_1404CA280
{
    int nMode;
    unsigned long long nIndex;
};

struct OptionalKey_1404CA280
{
    Key_1404CA280 tValue;
    bool bHasValue;
};

// Finds the entry named szName in the current mode's list and returns its mode and index, if any.
// 0x00000001404CA280
OptionalKey_1404CA280 sub_00000001404CA280(const char* szName)
{
    OptionalKey_1404CA280 tResult;
    tResult.bHasValue = false;
    int nMode = g_0000000141D706B0 != 1;
    unsigned long long nCount = g_0000000141D706B0 == 1 ? g_0000000141E157E0 : g_0000000141E15820;
    for (unsigned long long i = 0; i < nCount; ++i)
    {
        Entry_1404CA280* pEntry = nullptr;
        if (GetCount_1404CA280(nMode) > i)
        {
            if (void* p = GetEntry_1404CA280(nMode, i))
                pEntry = (Entry_1404CA280*)p;
        }
        if (NameEquals_1404CA280(pEntry->szName, szName))
        {
            Key_1404CA280 tKey;
            tKey.nMode = nMode;
            tKey.nIndex = i;
            tResult.tValue = tKey;
            tResult.bHasValue = true;
            break;
        }
    }
    return tResult;
}
