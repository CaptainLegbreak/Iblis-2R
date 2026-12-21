struct Entry_140D81310
{
    char pad0x000[0x110];
    unsigned int nHandle;           // 0x110
    char pad0x114[0x18C];
};

struct System_140D81310
{
    char pad0x0000[0x08];
    System_140D81310* pNext;        // 0x08 (link to the next system's link)
    char pad0x0010[0x238];
    int nEntries;                   // 0x248
    char pad0x024C[0x04];
    Entry_140D81310* pEntries;      // 0x250
    char pad0x0258[0x934C];
    unsigned int nType;             // 0x95A4
};

struct Settings_0000000140D5E9C0;
struct Holder_0000000140D5E9C0 { void* pFirst; Settings_0000000140D5E9C0* pSettings; };

extern Holder_0000000140D5E9C0* g_0000000141998658;   // 0x0000000141998658

inline System_140D81310* NextSystem_140D81310(System_140D81310* pSystem)
{
    System_140D81310* pLink = pSystem->pNext;
    return pLink ? (System_140D81310*)((char*)pLink - 8) : nullptr;
}

inline int FindEntry_140D81310(unsigned long long nHandle64, Entry_140D81310** ppEntry)
{
    unsigned int nHandle = (unsigned int)nHandle64;
    unsigned int nSerial = nHandle & 0xFFFF;
    unsigned int nIndex = (nHandle >> 16) & 0xFFF;
    unsigned int nType = nHandle >> 28;
    if (nSerial != 0)
    {
        System_140D81310* pHead = (System_140D81310*)g_0000000141998658->pFirst;
        for (System_140D81310* pSystem = NextSystem_140D81310(pHead); pSystem != pHead; pSystem = NextSystem_140D81310(pSystem))
        {
            if (pSystem->nType == nType)
            {
                Entry_140D81310* pEntries = pSystem->pEntries;
                if (pEntries == nullptr)
                    return 0x4F;
                if ((int)nIndex >= pSystem->nEntries)
                    return 0x24;
                Entry_140D81310* pEntry = &pEntries[nIndex];
                if (nSerial != 0xFFFF && pEntry->nHandle != nHandle)
                    return (unsigned int)((pEntry->nHandle & 0xFFFF) - nSerial) >= 2 ? 0xB : 0x24;
                *ppEntry = pEntry;
                return 0;
            }
        }
    }
    return 0x24;
}

int sub_0000000140D9A490(Entry_140D81310* pEntry, bool* pResult);   // 0x0000000140D9A490

// Resolve the sound handle before forwarding the request to the channel entry.
// 0x0000000140D81310
int sub_0000000140D81310(unsigned long long nHandle, bool* pResult)
{
    Entry_140D81310* pEntry;
    int nError = FindEntry_140D81310(nHandle, &pEntry);
    if (nError != 0)
    {
        if (pResult)
            *pResult = false;
        return nError;
    }
    return sub_0000000140D9A490(pEntry, pResult);
}
