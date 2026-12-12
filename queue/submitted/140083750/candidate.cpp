struct Entry_083750
{
    int nId;
    int nPad;
    void* pData;
};

struct Registry_083750
{
    char pad0[0x80];
    Entry_083750* pEntries;
    unsigned long long nCount;
};

extern Registry_083750* g_0000000141E11688;   // 0x0000000141E11688

// 0x0000000140083750
bool sub_0000000140083750(void* pUnused1, void* pUnused2, int nId)
{
    Registry_083750* pRegistry = g_0000000141E11688;
    Entry_083750* pEnd = pRegistry->pEntries + pRegistry->nCount;
    for (Entry_083750* pEntry = pRegistry->pEntries; pEntry != pEnd; ++pEntry)
    {
        if (pEntry->nId == nId)
            return true;
    }
    return false;
}
