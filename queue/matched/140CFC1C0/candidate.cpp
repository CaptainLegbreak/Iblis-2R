struct Entry_140CFC1C0
{
    char pad0x000[0x110];
    unsigned int nHandle;           // 0x110
    char pad0x114[0x18C];
};

struct System_140CFC1C0
{
    char pad0x0000[0x08];
    System_140CFC1C0* pNext;        // 0x08 (link to the next system's link)
    char pad0x0010[0x238];
    int nEntries;                   // 0x248
    char pad0x024C[0x04];
    Entry_140CFC1C0* pEntries;      // 0x250
    char pad0x0258[0x934C];
    unsigned int nType;             // 0x95A4
};

struct Settings_0000000140CDA760;
struct Holder_0000000140CDA760 { void* pFirst; Settings_0000000140CDA760* pSettings; };

extern Holder_0000000140CDA760* g_00000001418A95B8;   // 0x00000001418A95B8

inline System_140CFC1C0* NextSystem_140CFC1C0(System_140CFC1C0* pSystem)
{
    System_140CFC1C0* pLink = pSystem->pNext;
    return pLink ? (System_140CFC1C0*)((char*)pLink - 8) : nullptr;
}

inline int FindEntry_140CFC1C0(unsigned long long nHandle64, Entry_140CFC1C0** ppEntry)
{
    unsigned int nHandle = (unsigned int)nHandle64;
    unsigned int nSerial = nHandle & 0xFFFF;
    unsigned int nIndex = (nHandle >> 16) & 0xFFF;
    unsigned int nType = nHandle >> 28;
    if (nSerial != 0)
    {
        System_140CFC1C0* pHead = (System_140CFC1C0*)g_00000001418A95B8->pFirst;
        for (System_140CFC1C0* pSystem = NextSystem_140CFC1C0(pHead); pSystem != pHead; pSystem = NextSystem_140CFC1C0(pSystem))
        {
            if (pSystem->nType == nType)
            {
                Entry_140CFC1C0* pEntries = pSystem->pEntries;
                if (pEntries == nullptr)
                    return 0x4F;
                if ((int)nIndex >= pSystem->nEntries)
                    return 0x24;
                Entry_140CFC1C0* pEntry = &pEntries[nIndex];
                if (nSerial != 0xFFFF && pEntry->nHandle != nHandle)
                    return (unsigned int)((pEntry->nHandle & 0xFFFF) - nSerial) >= 2 ? 0xB : 0x24;
                *ppEntry = pEntry;
                return 0;
            }
        }
    }
    return 0x24;
}

int sub_0000000140D15EA0(Entry_140CFC1C0* pEntry, void* pData, bool bFirst, bool bSecond);   // 0x0000000140D15EA0

// Resolve the sound handle before forwarding the request to the channel entry.
// 0x0000000140CFC1C0
int sub_0000000140CFC1C0(unsigned long long nHandle, void* pData)
{
    Entry_140CFC1C0* pEntry;
    int nError = FindEntry_140CFC1C0(nHandle, &pEntry);
    if (nError != 0)
        return nError;
    return sub_0000000140D15EA0(pEntry, pData, true, false);
}
