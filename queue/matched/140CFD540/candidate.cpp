// Sets the data pointer of the slot a handle names (from 0x140CFB550's lookup): resolves a handle (type in the top 4 bits, slot index in bits 16-27, serial in the low 16)
// to its system's slot and validates it; returns an error code when the handle is stale or unknown.

struct Entry_140CFD540
{
    char pad0x000[0x70];
    void* pData;                    // 0x70
    char pad0x078[0x98];
    unsigned int nHandle;           // 0x110
    char pad0x114[0x18C];
};

struct System_140CFD540
{
    char pad0x0000[0x08];
    System_140CFD540* pNext;        // 0x08 (link to the next system's link)
    char pad0x0010[0x238];
    int nEntries;                   // 0x248
    char pad0x024C[0x04];
    Entry_140CFD540* pEntries;      // 0x250
    char pad0x0258[0x934C];
    unsigned int nType;             // 0x95A4
};

struct Settings_0000000140CDA760;
struct Holder_0000000140CDA760 { void* pFirst; Settings_0000000140CDA760* pSettings; };

extern Holder_0000000140CDA760* g_00000001418A95B8;   // 0x00000001418A95B8

inline System_140CFD540* NextSystem_140CFD540(System_140CFD540* pSystem)
{
    System_140CFD540* pLink = pSystem->pNext;
    return pLink ? (System_140CFD540*)((char*)pLink - 8) : nullptr;
}

inline int FindEntry_140CFD540(unsigned int nHandle, Entry_140CFD540** ppEntry, Entry_140CFD540** ppEntries)
{
    unsigned int nSerial = nHandle & 0xFFFF;
    unsigned int nIndex = (nHandle >> 16) & 0xFFF;
    unsigned int nType = nHandle >> 28;
    if (nSerial != 0)
    {
        System_140CFD540* pHead = (System_140CFD540*)g_00000001418A95B8->pFirst;
        for (System_140CFD540* pSystem = NextSystem_140CFD540(pHead); pSystem != pHead; pSystem = NextSystem_140CFD540(pSystem))
        {
            if (pSystem->nType == nType)
            {
                Entry_140CFD540* pEntries = pSystem->pEntries;
                if (pEntries == nullptr)
                    return 0x4F;
                if ((int)nIndex >= pSystem->nEntries)
                    return 0x24;
                Entry_140CFD540* pEntry = &pEntries[nIndex];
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

// 0x0000000140CFD540
int sub_0000000140CFD540(unsigned long long nHandle, void* pData)
{
    Entry_140CFD540* pEntry;
    Entry_140CFD540* pEntries;
    int nError = FindEntry_140CFD540((unsigned int)nHandle, &pEntry, &pEntries);
    if (nError != 0)
        return nError;
    pEntry->pData = pData;
    return 0;
}
