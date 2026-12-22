struct Sound_140D809D0
{
    char pad0x00[0x48];
    unsigned char nFlags;           // 0x48
};

struct Entry_140D7F510
{
    char pad0x000[0x90];
    Sound_140D809D0* pSound;        // 0x090
    char pad0x098[0x78];
    unsigned int nHandle;           // 0x110
    char pad0x114[0x11C];
    int nFirst;                     // 0x230
    int nSecond;                    // 0x234
    char pad0x238[0x68];
};

struct System_140D7F510
{
    char pad0x0000[0x08];
    System_140D7F510* pNext;        // 0x08 (link to the next system's link)
    char pad0x0010[0x238];
    int nEntries;                   // 0x248
    char pad0x024C[0x04];
    Entry_140D7F510* pEntries;      // 0x250
    char pad0x0258[0x934C];
    unsigned int nType;             // 0x95A4
};

struct Settings_0000000140D5E9C0;
struct Holder_0000000140D5E9C0 { void* pFirst; Settings_0000000140D5E9C0* pSettings; };

extern Holder_0000000140D5E9C0* g_0000000141998658;   // 0x0000000141998658

inline System_140D7F510* NextSystem_140D7F510(System_140D7F510* pSystem)
{
    System_140D7F510* pLink = pSystem->pNext;
    return pLink ? (System_140D7F510*)((char*)pLink - 8) : nullptr;
}

inline int FindEntry_140D7F510(unsigned long long nHandle64, Entry_140D7F510** ppEntry)
{
    unsigned int nHandle = (unsigned int)nHandle64;
    unsigned int nSerial = static_cast<unsigned short>(nHandle64);
    unsigned int nIndex = (nHandle >> 16) & 0xFFF;
    unsigned int nType = nHandle >> 28;
    if (nSerial != 0)
    {
        System_140D7F510* pHead = (System_140D7F510*)g_0000000141998658->pFirst;
        for (System_140D7F510* pSystem = NextSystem_140D7F510(pHead); pSystem != pHead; pSystem = NextSystem_140D7F510(pSystem))
        {
            if (pSystem->nType == nType)
            {
                Entry_140D7F510* pEntries = pSystem->pEntries;
                if (pEntries == nullptr)
                    return 0x4F;
                if ((int)nIndex >= pSystem->nEntries)
                    return 0x24;
                Entry_140D7F510* pEntry = &pEntries[nIndex];
                if (nSerial != 0xFFFF && pEntry->nHandle != nHandle)
                    return (unsigned int)((pEntry->nHandle & 0xFFFF) - nSerial) >= 2 ? 0xB : 0x24;
                *ppEntry = pEntry;
                return 0;
            }
        }
    }
    return 0x24;
}

static inline int GetValues_140D809D0(Entry_140D7F510* pEntry, int* pFirst, int* pSecond)
{
    if (!pEntry->pSound)
        return 0x24;
    if (!(pEntry->pSound->nFlags & 0x10))
        return 0x2F;
    if (pFirst)
        *pFirst = pEntry->nFirst;
    if (pSecond)
        *pSecond = pEntry->nSecond;
    return 0;
}

// Resolves the handle, then reads the two values kept on its entry (zeroed when the handle is not found).
// 0x0000000140D809D0
int sub_0000000140D809D0(unsigned long long nHandle, int* pFirst, int* pSecond)
{
    Entry_140D7F510* pEntry;
    int nResult = FindEntry_140D7F510(nHandle, &pEntry);
    if (nResult != 0)
    {
        if (pFirst)
            *pFirst = 0;
        if (pSecond)
            *pSecond = 0;
        return nResult;
    }
    nResult = GetValues_140D809D0(pEntry, pFirst, pSecond);
    return nResult;
}
