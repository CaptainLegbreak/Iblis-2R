typedef int (*Fn)(int);
extern Fn g_0000000141EDE3E8;   // 0x0000000141EDE3E8
// iblis: differs the hook is called here with a language id and returns one
extern int g_00000001419E94F4;   // 0x00000001419E94F4
extern int g_00000001419E8F44;   // 0x00000001419E8F44

// One cached string: language, the string's index, and the id it was looked up by.
struct CacheEntry_1406D0A10
{
    int nLanguage;              // 0x00
    int nIndex;                 // 0x04
    int nId;                    // 0x08
};

struct Cache_1406D0A10
{
    char pad0[0x88];
    CacheEntry_1406D0A10 aEntries[16];   // 0x88
    int nCount;                          // 0x148
};

struct Owner_1406D0A10
{
    char pad0[0x170];
    Cache_1406D0A10* pCache;    // 0x170
};

struct UI
{
    char pad0[0xC8];
    Owner_1406D0A10* pOwner;    // 0xC8
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

// Passes a language through the hook, mapping -1 to 0.
inline int ResolveLanguage_1406D0A10(int nLanguage)
{
    if (g_0000000141EDE3E8)
        nLanguage = g_0000000141EDE3E8(nLanguage);
    return nLanguage != -1 ? nLanguage : 0;
}

inline int GetLanguage_1406D0A10()
{
    int nLanguage = g_00000001419E94F4;
    if (nLanguage == -1)
        nLanguage = ResolveLanguage_1406D0A10(g_00000001419E8F44);
    return ResolveLanguage_1406D0A10(nLanguage);
}

// Looks an id up in the cache for the current language; a hit moves one place toward the front.
// 0x00000001406D0A10
int sub_00000001406D0A10(int nId)
{
    Owner_1406D0A10* pOwner = g_0000000141EF6910->pOwner;
    int nLanguage = GetLanguage_1406D0A10();
    Cache_1406D0A10* pCache = pOwner->pCache;
    for (int i = 0; i < pCache->nCount; ++i)
    {
        if (pCache->aEntries[i].nLanguage == nLanguage && pCache->aEntries[i].nId == nId)
        {
            int nIndex = pCache->aEntries[i].nIndex;
            if (i != 0)
            {
                CacheEntry_1406D0A10 tTemp = pCache->aEntries[i - 1];
                pCache->aEntries[i - 1] = pCache->aEntries[i];
                pCache->aEntries[i] = tTemp;
            }
            return nIndex;
        }
    }
    return nId;
}
