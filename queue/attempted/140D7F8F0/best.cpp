// Resolves a handle (type in the top 4 bits, slot index in bits 16-27, serial in the low 16)
// to its system's slot and validates it; returns an error code when the handle is stale or unknown.

struct Entry_140D7F8F0
{
    char pad0x000[0x70];
    void* pData;                    // 0x70
    char pad0x078[0x90 - 0x78];
    void* pSource;                  // 0x90
    char pad0x098[0x110 - 0x98];
    unsigned int nHandle;           // 0x110
    char pad0x114[0x194 - 0x114];
    int nValue;                     // 0x194
    char pad0x198[0x2A0 - 0x198];
};

struct System_140D7F8F0
{
    char pad0x0000[0x08];
    System_140D7F8F0* pNext;        // 0x08 (link to the next system's link)
    char pad0x0010[0x238];
    int nEntries;                   // 0x248
    char pad0x024C[0x04];
    Entry_140D7F8F0* pEntries;      // 0x250
    char pad0x0258[0x934C];
    unsigned int nType;             // 0x95A4
};

struct Settings_0000000140D5E9C0;
struct Holder_0000000140D5E9C0 { void* pFirst; Settings_0000000140D5E9C0* pSettings; };

extern Holder_0000000140D5E9C0* g_0000000141998658;   // 0x0000000141998658

inline System_140D7F8F0* NextSystem_140D7F8F0(System_140D7F8F0* pSystem)
{
    System_140D7F8F0* pLink = pSystem->pNext;
    return pLink ? (System_140D7F8F0*)((char*)pLink - 8) : nullptr;
}

inline int FindEntry_140D7F8F0(unsigned int nHandle, Entry_140D7F8F0** ppEntry, Entry_140D7F8F0** ppEntries)
{
    unsigned int nSerial = nHandle & 0xFFFF;
    unsigned int nIndex = (nHandle >> 16) & 0xFFF;
    unsigned int nType = nHandle >> 28;
    if (nSerial != 0)
    {
        System_140D7F8F0* pHead = (System_140D7F8F0*)g_0000000141998658->pFirst;
        for (System_140D7F8F0* pSystem = NextSystem_140D7F8F0(pHead); pSystem != pHead; pSystem = NextSystem_140D7F8F0(pSystem))
        {
            if (pSystem->nType == nType)
            {
                Entry_140D7F8F0* pEntries = pSystem->pEntries;
                if (pEntries == nullptr)
                    return 0x4F;
                if ((int)nIndex >= pSystem->nEntries)
                    return 0x24;
                Entry_140D7F8F0* pEntry = &pEntries[nIndex];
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

// Resolves the handle to its slot and reads the slot's value; the value is cleared on a lookup error.
// 0x0000000140D7F8F0
int sub_0000000140D7F8F0(unsigned long long nHandle, int* pValue)
{
    Entry_140D7F8F0* pEntry;
    Entry_140D7F8F0* pEntries;
    int nError = FindEntry_140D7F8F0((unsigned int)nHandle, &pEntry, &pEntries);
    if (nError != 0)
    {
        if (pValue)
            *pValue = 0;
        return nError;
    }
    if (!pValue)
        return 0x25;
    if (!pEntry->pSource)
        return 0x24;
    *pValue = pEntry->nValue;
    return nError;
}
