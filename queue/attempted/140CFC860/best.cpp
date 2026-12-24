struct Vec3_140CFC860 { float x; float y; float z; };
struct Owner_140CFC860 { char pad0x00[0x48]; unsigned char nFlags; };
struct Entry_140CFC860
{
    char pad0x000[0x90];
    Owner_140CFC860* pOwner;        // 0x90
    char pad0x098[0x78];
    unsigned int nHandle;           // 0x110
    unsigned int nFlags;            // 0x114
    char pad0x118[0x130];
    Vec3_140CFC860 tPosition;       // 0x248
    char pad0x254[0x4C];
};

struct System_140CFC860
{
    char pad0x0000[0x08];
    System_140CFC860* pNext;        // 0x08 (link to the next system's link)
    char pad0x0010[0x238];
    int nEntries;                   // 0x248
    char pad0x024C[0x04];
    Entry_140CFC860* pEntries;      // 0x250
    char pad0x0258[0x934C];
    unsigned int nType;             // 0x95A4
};

struct Settings_0000000140CDA760;
struct Holder_0000000140CDA760 { void* pFirst; Settings_0000000140CDA760* pSettings; };

extern Holder_0000000140CDA760* g_00000001418A95B8;   // 0x00000001418A95B8

inline System_140CFC860* NextSystem_140CFC860(System_140CFC860* pSystem)
{
    System_140CFC860* pLink = pSystem->pNext;
    return pLink ? (System_140CFC860*)((char*)pLink - 8) : nullptr;
}

inline int FindEntry_140CFC860(unsigned long long nHandle64, Entry_140CFC860** ppEntry)
{
    unsigned int nHandle = (unsigned int)nHandle64;
    unsigned int nSerial = nHandle & 0xFFFF;
    unsigned int nIndex = (nHandle >> 16) & 0xFFF;
    unsigned int nType = nHandle >> 28;
    if (nSerial != 0)
    {
        System_140CFC860* pHead = (System_140CFC860*)g_00000001418A95B8->pFirst;
        for (System_140CFC860* pSystem = NextSystem_140CFC860(pHead); pSystem != pHead; pSystem = NextSystem_140CFC860(pSystem))
        {
            if (pSystem->nType == nType)
            {
                Entry_140CFC860* pEntries = pSystem->pEntries;
                if (pEntries == nullptr)
                    return 0x4F;
                if ((int)nIndex >= pSystem->nEntries)
                    return 0x24;
                Entry_140CFC860* pEntry = &pEntries[nIndex];
                if (nSerial != 0xFFFF && pEntry->nHandle != nHandle)
                    return (unsigned int)((pEntry->nHandle & 0xFFFF) - nSerial) >= 2 ? 0xB : 0x24;
                if (pEntry->pOwner == nullptr)
                    return 0x24;
                *ppEntry = pEntry;
                return 0;
            }
        }
    }
    return 0x24;
}

// 0x0000000140CFC860
int sub_0000000140CFC860(unsigned long long nHandle, const Vec3_140CFC860* pPosition)
{
    Entry_140CFC860* pEntry;
    int nError = FindEntry_140CFC860(nHandle, &pEntry);
    if (nError != 0)
        return nError;
    if ((pEntry->pOwner->nFlags & 0x10) == 0)
        return 0x2F;
    if (pPosition == nullptr)
        return 0x25;
    pEntry->tPosition = *pPosition;
    pEntry->nFlags |= 0x10;
    return 0;
}
