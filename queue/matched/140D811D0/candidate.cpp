// Resolves a handle (type in the top 4 bits, slot index in bits 16-27, serial in the low 16)
// to its system's slot and validates it; returns an error code when the handle is stale or unknown (as in 0x140D7FA20).

struct Object_140D811D0
{
    char pad0x00[0x48];
    unsigned char nFlags;           // 0x48
};

struct Entry_140D811D0
{
    char pad0x000[0x70];
    void* pData;                    // 0x70
    char pad0x078[0x18];
    Object_140D811D0* pObject;      // 0x90
    char pad0x098[0x78];
    unsigned int nHandle;           // 0x110
    char pad0x114[0x174];
    int nValue;                     // 0x288
    char pad0x28C[0x14];
};

struct System_140D811D0
{
    char pad0x0000[0x08];
    System_140D811D0* pNext;        // 0x08 (link to the next system's link)
    char pad0x0010[0x238];
    int nEntries;                   // 0x248
    char pad0x024C[0x04];
    Entry_140D811D0* pEntries;      // 0x250
    char pad0x0258[0x934C];
    unsigned int nType;             // 0x95A4
};

struct Settings_0000000140D5E9C0;
struct Holder_0000000140D5E9C0 { void* pFirst; Settings_0000000140D5E9C0* pSettings; };

extern Holder_0000000140D5E9C0* g_0000000141998658;   // 0x0000000141998658

inline System_140D811D0* NextSystem_140D811D0(System_140D811D0* pSystem)
{
    System_140D811D0* pLink = pSystem->pNext;
    return pLink ? (System_140D811D0*)((char*)pLink - 8) : nullptr;
}

inline int FindEntry_140D811D0(void* pHandle, Entry_140D811D0** ppEntry, Entry_140D811D0** ppEntries)
{
    unsigned int nHandle = (unsigned int)(unsigned long long)pHandle;
    unsigned int nSerial = nHandle & 0xFFFF;
    unsigned int nIndex = (nHandle >> 16) & 0xFFF;
    unsigned int nType = nHandle >> 28;
    if (nSerial != 0)
    {
        System_140D811D0* pHead = (System_140D811D0*)g_0000000141998658->pFirst;
        for (System_140D811D0* pSystem = NextSystem_140D811D0(pHead); pSystem != pHead; pSystem = NextSystem_140D811D0(pSystem))
        {
            if (pSystem->nType == nType)
            {
                Entry_140D811D0* pEntries = pSystem->pEntries;
                if (pEntries == nullptr)
                    return 0x4F;
                if ((int)nIndex >= pSystem->nEntries)
                    return 0x24;
                Entry_140D811D0* pEntry = &pEntries[nIndex];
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

// Resolves the handle to its slot and reads the slot's value, which needs the slot's object to be ready (flag 0x10);
// a failed lookup also clears *pValue.
// 0x0000000140D811D0
int sub_0000000140D811D0(void* pHandle, int* pValue)
{
    Entry_140D811D0* pEntry;
    Entry_140D811D0* pEntries;
    int nResult = FindEntry_140D811D0(pHandle, &pEntry, &pEntries);
    if (nResult != 0)
    {
        if (pValue)
            *pValue = 0;
        return nResult;
    }
    Object_140D811D0* pObject = pEntry->pObject;
    if (!pObject)
        nResult = 0x24;
    else if (!(pObject->nFlags & 0x10))
        nResult = 0x2F;
    else if (!pValue)
        nResult = 0x25;
    else
        *pValue = pEntry->nValue;
    return nResult;
}
