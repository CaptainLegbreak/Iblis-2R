typedef void (*ReleaseFn_141434B20)(void* pData);

struct Context_141434B20
{
    unsigned char unk0x00[0x20];
    ReleaseFn_141434B20 pfnReleaseValue;   // 0x20
    ReleaseFn_141434B20 pfnReleaseKey;     // 0x28

    void* SetEntry(struct Entry_141434B20* pEntry, int nType, void* pValue, void* pKey);
};

struct Entry_141434B20
{
    int nType;          // 0x00
    void* pKey;         // 0x08
    void* pValue;       // 0x10
};

// Replaces an entry's type, key and value. The old value goes to the context's release callback unless it is the
// new one; the old key does too when the context has a callback for keys, otherwise it is returned to the caller.
// 0x0000000141434B20
void* Context_141434B20::SetEntry(Entry_141434B20* pEntry, int nType, void* pValue, void* pKey)
{
    void* pOldKey = pEntry->pKey;
    if (pfnReleaseValue && pEntry->pValue && pEntry->pValue != pValue)
        pfnReleaseValue(pEntry->pValue);
    if (pfnReleaseKey)
    {
        if (pOldKey && pOldKey != pKey)
            pfnReleaseKey(pOldKey);
        pOldKey = 0;
    }
    pEntry->pValue = pValue;
    pEntry->pKey = pKey;
    pEntry->nType = nType;
    return pOldKey;
}
