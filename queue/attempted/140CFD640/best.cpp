struct Entry_140CFD640
{
    char pad0x000[0x70];
    void* pUserData;                // 0x070
    char pad0x078[0x98];
    unsigned int nHandle;           // 0x110
    char pad0x114[0x18C];
};

struct System_140CFD640
{
    char pad0x0000[0x08];
    System_140CFD640* pNext;        // 0x08 (link to the next system's link)
    char pad0x0010[0x238];
    int nEntries;                   // 0x248
    char pad0x024C[0x04];
    Entry_140CFD640* pEntries;      // 0x250
    char pad0x0258[0x934C];
    unsigned int nType;             // 0x95A4
};

struct Settings_0000000140CDA760;
struct Holder_0000000140CDA760 { void* pFirst; Settings_0000000140CDA760* pSettings; };

extern Holder_0000000140CDA760* g_00000001418A95B8;   // 0x00000001418A95B8

inline System_140CFD640* NextSystem_140CFD640(System_140CFD640* pSystem)
{
    System_140CFD640* pLink = pSystem->pNext;
    return pLink ? (System_140CFD640*)((char*)pLink - 8) : nullptr;
}

inline int FindEntry_140CFD640(unsigned long long nHandle64, Entry_140CFD640** ppEntry)
{
    unsigned int nHandle = (unsigned int)nHandle64;
    unsigned int nSerial = static_cast<unsigned short>(nHandle64);
    unsigned int nIndex = (nHandle >> 16) & 0xFFF;
    unsigned int nType = nHandle >> 28;
    if (nSerial != 0)
    {
        System_140CFD640* pHead = (System_140CFD640*)g_00000001418A95B8->pFirst;
        for (System_140CFD640* pSystem = NextSystem_140CFD640(pHead); pSystem != pHead; pSystem = NextSystem_140CFD640(pSystem))
        {
            if (pSystem->nType == nType)
            {
                Entry_140CFD640* pEntries = pSystem->pEntries;
                if (pEntries == nullptr)
                    return 0x4F;
                if ((int)nIndex >= pSystem->nEntries)
                    return 0x24;
                struct W_pEntry_7 { Entry_140CFD640* v; }; W_pEntry_7 w_pEntry; w_pEntry.v = &pEntries[nIndex];
                if (nSerial != 0xFFFF && w_pEntry.v->nHandle != nHandle)
                    return (unsigned int)((w_pEntry.v->nHandle & 0xFFFF) - nSerial) >= 2 ? 0xB : 0x24;
                *ppEntry = w_pEntry.v;
                return 0;
            }
        }
    }
    return 0x24;
}

static inline int GetUserData_140CFD640(Entry_140CFD640* pEntry, void** ppUserData)
{
    if (!ppUserData)
        return 0x25;
    *ppUserData = pEntry->pUserData;
    return 0;
}

// Resolves the handle, then reads the pointer the game keeps on the sound (null when the handle is not found).
// 0x0000000140CFD640
int sub_0000000140CFD640(unsigned long long nHandle, void** ppUserData)
{
    Entry_140CFD640* pEntry;
    int nResult = FindEntry_140CFD640(nHandle, &pEntry);
    if (nResult != 0)
    {
        if (ppUserData)
            *ppUserData = nullptr;
        return nResult;
    }
    return GetUserData_140CFD640(pEntry, ppUserData);
}
