// 0x0000000140D7F820  resolves a handle (type in the top 4 bits, slot index in bits 16-27, serial in the low 16)
// to its system's slot and validates it; returns an error code when the handle is stale or unknown.

struct Entry_140D7F820
{
    char pad0x000[0x110];
    unsigned int nHandle;           // 0x110
    char pad0x114[0x18C];
};

struct System_140D7F820
{
    char pad0x0000[0x08];
    System_140D7F820* pNext;        // 0x08 (link to the next system's link)
    char pad0x0010[0x238];
    int nEntries;                   // 0x248
    char pad0x024C[0x04];
    Entry_140D7F820* pEntries;      // 0x250
    char pad0x0258[0x934C];
    unsigned int nType;             // 0x95A4
};

struct Settings_0000000140D5E9C0;
struct Holder_0000000140D5E9C0 { void* pFirst; Settings_0000000140D5E9C0* pSettings; };

extern Holder_0000000140D5E9C0* g_0000000141998658;   // 0x0000000141998658
int sub_0000000140D99380(Entry_140D7F820* pEntry, Entry_140D7F820* pEntries, int nFlags);   // 0x0000000140D99380

inline System_140D7F820* NextSystem_140D7F820(System_140D7F820* pSystem)
{
    System_140D7F820* pLink = pSystem->pNext;
    return pLink ? (System_140D7F820*)((char*)pLink - 8) : nullptr;
}

inline int FindEntry_140D7F820(unsigned int nHandle, Entry_140D7F820** ppEntry, Entry_140D7F820** ppEntries)
{
    unsigned int nSerial = nHandle & 0xFFFF;
    unsigned int nIndex = (nHandle >> 16) & 0xFFF;
    unsigned int nType = nHandle >> 28;
    if (nSerial != 0)
    {
        System_140D7F820* pHead = (System_140D7F820*)g_0000000141998658->pFirst;
        for (System_140D7F820* pSystem = NextSystem_140D7F820(pHead); pSystem != pHead; pSystem = NextSystem_140D7F820(pSystem))
        {
            if (pSystem->nType == nType)
            {
                Entry_140D7F820* pEntries = pSystem->pEntries;
                if (pEntries == nullptr)
                    return 0x4F;
                if ((int)nIndex >= pSystem->nEntries)
                    return 0x24;
                Entry_140D7F820* pEntry = &pEntries[nIndex];
                if (nSerial != 0xFFFF && pEntry->nHandle != nHandle)
                    return (unsigned int)((pEntry->nHandle & 0xFFFF) - nSerial) >= 2 ? 0xB : 0x24;
                *ppEntry = pEntry;
                *ppEntries = pEntries;
                return 0;
            }
        }
    }
    return 0x24;
}

// 0x0000000140D7F820
int sub_0000000140D7F820(unsigned long long nHandle)
{
    Entry_140D7F820* pEntry;
    Entry_140D7F820* pEntries;
    int nError = FindEntry_140D7F820((unsigned int)nHandle, &pEntry, &pEntries);
    if (nError != 0)
        return nError;
    return sub_0000000140D99380(pEntry, pEntries, 0);
}
