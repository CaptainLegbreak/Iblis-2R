struct Lock_140BC8180;
void sub_0000000140BC8180(Lock_140BC8180* pLock);   // 0x0000000140BC8180

struct Registry_140B39CB0
{
    char pad000[0x130];
    char lock[0xA0];                               // 0x130
    void** ppItems;                                // 0x1D0
    unsigned int nItems;                           // 0x1D8
};

inline unsigned int FindIndex(Registry_140B39CB0* pRegistry, void* pItem)
{
    for (unsigned int i = 0; i < pRegistry->nItems; ++i)
        if (pItem == pRegistry->ppItems[i])
            return i;
    return pRegistry->nItems;
}

// Removes an item from the registry by swapping the last entry into its place, then releases the lock.
// 0x0000000140B39CB0
void sub_0000000140B39CB0(Registry_140B39CB0* pRegistry, void* pItem)
{
    unsigned int i = FindIndex(pRegistry, pItem);
    if (i < pRegistry->nItems)
    {
        if (i < pRegistry->nItems - 1)
            pRegistry->ppItems[i] = *(pRegistry->ppItems + pRegistry->nItems - 1);
        --pRegistry->nItems;
    }
    sub_0000000140BC8180(reinterpret_cast<Lock_140BC8180*>(pRegistry->lock));
}
