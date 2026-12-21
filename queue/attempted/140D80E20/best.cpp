// Sets the value at +0x284 of the slot a handle names (lookup as in 0x140D81810), when the slot's info allows it
// (flag 0x10) and the value is between 0 and the limit.

struct Info_140D80E20
{
    char pad00[0x48];
    unsigned char nFlags;           // 0x48
};

extern float g_00000001418229D0;   // 0x00000001418229D0

struct Entry_140D80E20
{
    char pad0x000[0x90];
    Info_140D80E20* pInfo;          // 0x90
    char pad0x098[0x78];
    unsigned int nHandle;           // 0x110
    char pad0x114[0x170];
    float fValue;                   // 0x284
    char pad0x288[0x18];
};

struct System_140D80E20
{
    char pad0x0000[0x08];
    System_140D80E20* pNext;        // 0x08 (link to the next system's link)
    char pad0x0010[0x238];
    int nEntries;                   // 0x248
    char pad0x024C[0x04];
    Entry_140D80E20* pEntries;      // 0x250
    char pad0x0258[0x934C];
    unsigned int nType;             // 0x95A4
};

struct Settings_0000000140D5E9C0;
struct Holder_0000000140D5E9C0 { void* pFirst; Settings_0000000140D5E9C0* pSettings; };

extern Holder_0000000140D5E9C0* g_0000000141998658;   // 0x0000000141998658

inline System_140D80E20* NextSystem_140D80E20(System_140D80E20* pSystem)
{
    System_140D80E20* pLink = pSystem->pNext;
    return pLink ? (System_140D80E20*)((char*)pLink - 8) : nullptr;
}

inline int FindEntry_140D80E20(unsigned int nHandle, Entry_140D80E20** ppEntry, Entry_140D80E20** ppEntries)
{
    unsigned int nSerial = nHandle & 0xFFFF;
    unsigned int nIndex = (nHandle >> 16) & 0xFFF;
    unsigned int nType = nHandle >> 28;
    if (nSerial != 0)
    {
        System_140D80E20* pHead = (System_140D80E20*)g_0000000141998658->pFirst;
        for (System_140D80E20* pSystem = NextSystem_140D80E20(pHead); pSystem != pHead; pSystem = NextSystem_140D80E20(pSystem))
        {
            if (pSystem->nType == nType)
            {
                Entry_140D80E20* pEntries = pSystem->pEntries;
                if (pEntries == nullptr)
                    return 0x4F;
                if ((int)nIndex >= pSystem->nEntries)
                    return 0x24;
                Entry_140D80E20* pEntry = &pEntries[nIndex];
                if (nSerial != 0xFFFF && pEntry->nHandle != nHandle)
                    return (unsigned int)((pEntry->nHandle & 0xFFFF) - nSerial) >= 2 ? 0xB : 0x24;
                if (!pEntry->pInfo)
                    break;
                *ppEntry = pEntry;
                *ppEntries = pEntries;
                return 0;
            }
        }
    }
    return 0x24;
}

// 0x0000000140D80E20
int sub_0000000140D80E20(unsigned long long nHandle, float fValue)
{
    Entry_140D80E20* pEntry;
    Entry_140D80E20* pEntries;
    int nError = FindEntry_140D80E20((unsigned int)nHandle, &pEntry, &pEntries);
    if (nError != 0)
        return nError;
    if (!(pEntry->pInfo->nFlags & 0x10))
        return 0x2F;
    if (fValue < 0.0f || fValue > g_00000001418229D0)
        return 0x25;
    pEntry->fValue = fValue;
    return 0;
}
