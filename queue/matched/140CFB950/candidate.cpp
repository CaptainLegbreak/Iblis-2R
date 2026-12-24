// Ported by tools/clone_port.py from the verified 0x0000000140CFB750 (sub_0000000140CFB750): the same code once relocations are masked.
// Resolves a handle (type in the top 4 bits, slot index in bits 16-27, serial in the low 16)
// to its system's slot and validates it; returns an error code when the handle is stale or unknown.

struct Entry_140CFB750
{
    char pad0x000[0x70];
    void* pData;                    // 0x70
    char pad0x078[0x98];
    unsigned int nHandle;           // 0x110
    char pad0x114[0x18C];
};

struct System_140CFB750
{
    char pad0x0000[0x08];
    System_140CFB750* pNext;        // 0x08 (link to the next system's link)
    char pad0x0010[0x238];
    int nEntries;                   // 0x248
    char pad0x024C[0x04];
    Entry_140CFB750* pEntries;      // 0x250
    char pad0x0258[0x934C];
    unsigned int nType;             // 0x95A4
};

struct Settings_0000000140CDA760;
struct Holder_0000000140CDA760 { void* pFirst; Settings_0000000140CDA760* pSettings; };

extern Holder_0000000140CDA760* g_00000001418A95B8;   // 0x00000001418A95B8

inline System_140CFB750* NextSystem_140CFB750(System_140CFB750* pSystem)
{
    System_140CFB750* pLink = pSystem->pNext;
    return pLink ? (System_140CFB750*)((char*)pLink - 8) : nullptr;
}

inline int FindEntry_140CFB750(unsigned int nHandle, Entry_140CFB750** ppEntry, Entry_140CFB750** ppEntries)
{
    unsigned int nSerial = nHandle & 0xFFFF;
    unsigned int nIndex = (nHandle >> 16) & 0xFFF;
    unsigned int nType = nHandle >> 28;
    if (nSerial != 0)
    {
        System_140CFB750* pHead = (System_140CFB750*)g_00000001418A95B8->pFirst;
        for (System_140CFB750* pSystem = NextSystem_140CFB750(pHead); pSystem != pHead; pSystem = NextSystem_140CFB750(pSystem))
        {
            if (pSystem->nType == nType)
            {
                Entry_140CFB750* pEntries = pSystem->pEntries;
                if (pEntries == nullptr)
                    return 0x4F;
                if ((int)nIndex >= pSystem->nEntries)
                    return 0x24;
                Entry_140CFB750* pEntry = &pEntries[nIndex];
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

int sub_0000000140D15280(void* pThis, float fSpeed);   // 0x0000000140D15280

// Resolves the handle to its playback slot and sets its speed; returns the lookup's error code otherwise.
// 0x0000000140CFB950
int sub_0000000140CFB950(unsigned long long nHandle, float fSpeed)
{
    Entry_140CFB750* pEntry;
    Entry_140CFB750* pEntries;
    int nError = FindEntry_140CFB750((unsigned int)nHandle, &pEntry, &pEntries);
    if (nError != 0)
        return nError;
    return sub_0000000140D15280(pEntry, fSpeed);
}
