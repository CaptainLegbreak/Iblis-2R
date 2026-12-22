struct Vec3_140D80B30 { float x; float y; float z; };
struct Owner_140D80B30 { char pad0x00[0x48]; unsigned char nFlags; };
struct Entry_140D80B30
{
    char pad0x000[0x90];
    Owner_140D80B30* pOwner;        // 0x90
    char pad0x098[0x78];
    unsigned int nHandle;           // 0x110
    unsigned int nFlags;            // 0x114
    char pad0x118[0x130];
    Vec3_140D80B30 tPosition;       // 0x248
    char pad0x254[0x4C];
};

struct System_140D80B30
{
    char pad0x0000[0x08];
    System_140D80B30* pNext;        // 0x08 (link to the next system's link)
    char pad0x0010[0x238];
    int nEntries;                   // 0x248
    char pad0x024C[0x04];
    Entry_140D80B30* pEntries;      // 0x250
    char pad0x0258[0x934C];
    unsigned int nType;             // 0x95A4
};

struct Settings_0000000140D5E9C0;
struct Holder_0000000140D5E9C0 { void* pFirst; Settings_0000000140D5E9C0* pSettings; };

extern Holder_0000000140D5E9C0* g_0000000141998658;   // 0x0000000141998658

inline System_140D80B30* NextSystem_140D80B30(System_140D80B30* pSystem)
{
    System_140D80B30* pLink = pSystem->pNext;
    return pLink ? (System_140D80B30*)((char*)pLink - 8) : nullptr;
}

inline int FindEntry_140D80B30(unsigned long long nHandle64, Entry_140D80B30** ppEntry)
{
    unsigned int nHandle = (unsigned int)nHandle64;
    unsigned int nSerial = nHandle & 0xFFFF;
    unsigned int nIndex = (nHandle >> 16) & 0xFFF;
    unsigned int nType = nHandle >> 28;
    if (nSerial != 0)
    {
        System_140D80B30* pHead = (System_140D80B30*)g_0000000141998658->pFirst;
        for (System_140D80B30* pSystem = NextSystem_140D80B30(pHead); pSystem != pHead; pSystem = NextSystem_140D80B30(pSystem))
        {
            if (pSystem->nType == nType)
            {
                Entry_140D80B30* pEntries = pSystem->pEntries;
                if (pEntries == nullptr)
                    return 0x4F;
                if ((int)nIndex >= pSystem->nEntries)
                    return 0x24;
                Entry_140D80B30* pEntry = &pEntries[nIndex];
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

// 0x0000000140D80B30
int sub_0000000140D80B30(unsigned long long nHandle, const Vec3_140D80B30* pPosition)
{
    Entry_140D80B30* pEntry;
    int nError = FindEntry_140D80B30(nHandle, &pEntry);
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
