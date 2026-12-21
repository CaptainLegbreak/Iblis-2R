struct Entry_140D80140
{
    char pad0x000[0x110];
    unsigned int nHandle;           // 0x110
    char pad0x114[8];
    unsigned int nValue;            // 0x11C
    char pad0x120[0x180];
};

struct System_140D80140
{
    char pad0x0000[0x08];
    System_140D80140* pNext;        // 0x08 (link to the next system's link)
    char pad0x0010[0x238];
    int nEntries;                   // 0x248
    char pad0x024C[0x04];
    Entry_140D80140* pEntries;      // 0x250
    char pad0x0258[0x934C];
    unsigned int nType;             // 0x95A4
};

struct Settings_0000000140D5E9C0;
struct Holder_0000000140D5E9C0 { void* pFirst; Settings_0000000140D5E9C0* pSettings; };

extern Holder_0000000140D5E9C0* g_0000000141998658;   // 0x0000000141998658

inline System_140D80140* NextSystem_140D80140(System_140D80140* pSystem)
{
    System_140D80140* pLink = pSystem->pNext;
    return pLink ? (System_140D80140*)((char*)pLink - 8) : nullptr;
}

inline int FindEntry_140D80140(unsigned long long nHandle64, Entry_140D80140** ppEntry)
{
    unsigned int nHandle = (unsigned int)nHandle64;
    unsigned int nSerial = nHandle & 0xFFFF;
    unsigned int nIndex = (nHandle >> 16) & 0xFFF;
    unsigned int nType = nHandle >> 28;
    if (nSerial != 0)
    {
        System_140D80140* pHead = (System_140D80140*)g_0000000141998658->pFirst;
        for (System_140D80140* pSystem = NextSystem_140D80140(pHead); pSystem != pHead; pSystem = NextSystem_140D80140(pSystem))
        {
            if (pSystem->nType == nType)
            {
                Entry_140D80140* pEntries = pSystem->pEntries;
                if (pEntries == nullptr)
                    return 0x4F;
                if ((int)nIndex >= pSystem->nEntries)
                    return 0x24;
                Entry_140D80140* pEntry = &pEntries[nIndex];
                if (nSerial != 0xFFFF && pEntry->nHandle != nHandle)
                    return (unsigned int)((pEntry->nHandle & 0xFFFF) - nSerial) >= 2 ? 0xB : 0x24;
                *ppEntry = pEntry;
                return 0;
            }
        }
    }
    return 0x24;
}

int sub_0000000140D96390(Entry_140D80140* pEntry);   // 0x0000000140D96390

// Resolve the sound handle before forwarding the request to the channel entry.
// 0x0000000140D80140
int sub_0000000140D80140(unsigned long long nHandle, unsigned int nValue)
{
    Entry_140D80140* pEntry;
    int nError = FindEntry_140D80140(nHandle, &pEntry);
    if (nError != 0)
        return nError;
    if (nValue <= 0x100)
    {
        pEntry->nValue = nValue;
        return sub_0000000140D96390(pEntry);
    }
    return 0x25;
}
