// Turns on the sync callback of the slot a handle names (same handle lookup as 0x140D81810): resolves a handle
// (type in the top 4 bits, slot index in bits 16-27, serial in the low 16) to its system's slot and validates it;
// returns an error code when the handle is stale, unknown or the slot has no channel.

typedef void (*SyncCallback_140D80590)(int nId, int nType, unsigned int nIndex, void* pData);
void sub_0000000140D58440(int nId, int nType, unsigned int nIndex, void* pData);   // 0x0000000140D58440

struct Channel_140D80590;

struct Entry_140D80590
{
    char pad0x000[0x90];
    Channel_140D80590* pChannel;    // 0x90
    char pad0x098[0x78];
    unsigned int nHandle;           // 0x110
    char pad0x114[0x184];
    SyncCallback_140D80590 pfnSyncCallback; // 0x298
};

struct System_140D80590
{
    char pad0x0000[0x08];
    System_140D80590* pNext;        // 0x08 (link to the next system's link)
    char pad0x0010[0x238];
    int nEntries;                   // 0x248
    char pad0x024C[0x04];
    Entry_140D80590* pEntries;      // 0x250
    char pad0x0258[0x934C];
    unsigned int nType;             // 0x95A4
};

struct Settings_0000000140D5E9C0;
struct Holder_0000000140D5E9C0 { void* pFirst; Settings_0000000140D5E9C0* pSettings; };

extern Holder_0000000140D5E9C0* g_0000000141998658;   // 0x0000000141998658

inline System_140D80590* NextSystem_140D80590(System_140D80590* pSystem)
{
    System_140D80590* pLink = pSystem->pNext;
    return pLink ? (System_140D80590*)((char*)pLink - 8) : nullptr;
}

inline int FindEntry_140D80590(unsigned int nHandle, unsigned int* pIndex, Entry_140D80590** ppEntries)
{
    unsigned int nSerial = nHandle & 0xFFFF;
    unsigned int nIndex = (nHandle >> 16) & 0xFFF;
    unsigned int nType = nHandle >> 28;
    if (nSerial != 0)
    {
        System_140D80590* pHead = (System_140D80590*)g_0000000141998658->pFirst;
        for (System_140D80590* pSystem = NextSystem_140D80590(pHead); pSystem != pHead; pSystem = NextSystem_140D80590(pSystem))
        {
            if (pSystem->nType == nType)
            {
                Entry_140D80590* pEntries = pSystem->pEntries;
                if (pEntries == nullptr)
                    return 0x4F;
                if ((int)nIndex >= pSystem->nEntries)
                    return 0x24;
                Entry_140D80590* pEntry = &pEntries[nIndex];
                if (nSerial != 0xFFFF && pEntry->nHandle != nHandle)
                    return (unsigned int)((pEntry->nHandle & 0xFFFF) - nSerial) >= 2 ? 0xB : 0x24;
                *pIndex = nIndex;
                *ppEntries = pEntries;
                return 0;
            }
        }
    }
    return 0x24;
}

// 0x0000000140D80590
int sub_0000000140D80590(unsigned long long nHandle)
{
    unsigned int nIndex;
    Entry_140D80590* pEntries;
    int nError = FindEntry_140D80590((unsigned int)nHandle, &nIndex, &pEntries);
    if (nError == 0)
    {
        if (pEntries[nIndex].pChannel == nullptr)
            nError = 0x24;
        else
            pEntries[nIndex].pfnSyncCallback = sub_0000000140D58440;
    }
    return nError;
}
