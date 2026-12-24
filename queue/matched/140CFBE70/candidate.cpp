struct Entry_140CFBE70
{
    char pad0x000[0x110];
    unsigned int nHandle;           // 0x110
    char pad0x114[8];
    unsigned int nValue;            // 0x11C
    char pad0x120[0x180];
};

struct System_140CFBE70
{
    char pad0x0000[0x08];
    System_140CFBE70* pNext;        // 0x08 (link to the next system's link)
    char pad0x0010[0x238];
    int nEntries;                   // 0x248
    char pad0x024C[0x04];
    Entry_140CFBE70* pEntries;      // 0x250
    char pad0x0258[0x934C];
    unsigned int nType;             // 0x95A4
};

struct Settings_0000000140CDA760;
struct Holder_0000000140CDA760 { void* pFirst; Settings_0000000140CDA760* pSettings; };

extern Holder_0000000140CDA760* g_00000001418A95B8;   // 0x00000001418A95B8

inline System_140CFBE70* NextSystem_140CFBE70(System_140CFBE70* pSystem)
{
    System_140CFBE70* pLink = pSystem->pNext;
    return pLink ? (System_140CFBE70*)((char*)pLink - 8) : nullptr;
}

inline int FindEntry_140CFBE70(unsigned long long nHandle64, Entry_140CFBE70** ppEntry)
{
    unsigned int nHandle = (unsigned int)nHandle64;
    unsigned int nSerial = nHandle & 0xFFFF;
    unsigned int nIndex = (nHandle >> 16) & 0xFFF;
    unsigned int nType = nHandle >> 28;
    if (nSerial != 0)
    {
        System_140CFBE70* pHead = (System_140CFBE70*)g_00000001418A95B8->pFirst;
        for (System_140CFBE70* pSystem = NextSystem_140CFBE70(pHead); pSystem != pHead; pSystem = NextSystem_140CFBE70(pSystem))
        {
            if (pSystem->nType == nType)
            {
                Entry_140CFBE70* pEntries = pSystem->pEntries;
                if (pEntries == nullptr)
                    return 0x4F;
                if ((int)nIndex >= pSystem->nEntries)
                    return 0x24;
                Entry_140CFBE70* pEntry = &pEntries[nIndex];
                if (nSerial != 0xFFFF && pEntry->nHandle != nHandle)
                    return (unsigned int)((pEntry->nHandle & 0xFFFF) - nSerial) >= 2 ? 0xB : 0x24;
                *ppEntry = pEntry;
                return 0;
            }
        }
    }
    return 0x24;
}

int sub_0000000140D120C0(Entry_140CFBE70* pEntry);   // 0x0000000140D120C0

// Resolve the sound handle before forwarding the request to the channel entry.
// 0x0000000140CFBE70
int sub_0000000140CFBE70(unsigned long long nHandle, unsigned int nValue)
{
    Entry_140CFBE70* pEntry;
    int nError = FindEntry_140CFBE70(nHandle, &pEntry);
    if (nError != 0)
        return nError;
    if (nValue <= 0x100)
    {
        pEntry->nValue = nValue;
        return sub_0000000140D120C0(pEntry);
    }
    return 0x25;
}
