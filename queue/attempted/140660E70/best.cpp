typedef int (*Fn)(int);
extern Fn g_0000000141DEF180;   // 0x0000000141DEF180
// iblis: differs the hook is called here with a language id and returns one
extern int g_00000001418FAAE4;   // 0x00000001418FAAE4
extern int g_00000001418FA494;   // 0x00000001418FA494

// One cached string: language, the string's index, and the id it was looked up by.
struct CacheEntry_140660E70
{
    int nLanguage;              // 0x00
    int nIndex;                 // 0x04
    int nId;                    // 0x08
};

struct Cache_140660E70
{
    char pad0[0x88];
    CacheEntry_140660E70 aEntries[16];   // 0x88
    int nCount;                          // 0x148
};

struct Owner_140660E70
{
    char pad0[0x170];
    Cache_140660E70* pCache;    // 0x170
};

struct UI
{
    char pad0[0xC8];
    Owner_140660E70* pOwner;    // 0xC8
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

// Passes a language through the hook, mapping -1 to 0.
inline int ResolveLanguage_140660E70(int nLanguage)
{
    if (g_0000000141DEF180)
        nLanguage = g_0000000141DEF180(nLanguage);
    return nLanguage != -1 ? nLanguage : 0;
}

inline int GetLanguage_140660E70()
{
    int nLanguage = g_00000001418FAAE4;
    if (nLanguage == -1)
        nLanguage = ResolveLanguage_140660E70(g_00000001418FA494);
    return ResolveLanguage_140660E70(nLanguage);
}

// Looks an id up in the cache for the current language; a hit moves one place toward the front.
// 0x0000000140660E70
int sub_0000000140660E70(int nId)
{
    Owner_140660E70* pOwner = g_0000000141E076A8->pOwner;
    int nLanguage = GetLanguage_140660E70();
    Cache_140660E70* pCache = pOwner->pCache;
    for (int i = 0; i < pCache->nCount; ++i)
    {
        if (pCache->aEntries[i].nLanguage == nLanguage && pCache->aEntries[i].nId == nId)
        {
            int nIndex = pCache->aEntries[i].nIndex;
            if (i != 0)
            {
                CacheEntry_140660E70 tTemp = pCache->aEntries[i - 1];
                pCache->aEntries[i - 1] = pCache->aEntries[i];
                pCache->aEntries[i] = tTemp;
            }
            return nIndex;
        }
    }
    return nId;
}
