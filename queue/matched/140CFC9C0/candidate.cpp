struct Key_140CFC9C0
{
    float fTime;
    float fValue;
    float fExtra;
};

struct Entry_140CFB240
{
    char pad0x000[0x110];
    unsigned int nHandle;           // 0x110
    unsigned int nFlags;            // 0x114
    char pad0x118[0x160];
    const Key_140CFC9C0* pKeys;     // 0x278
    int nKeys;                      // 0x280
    char pad0x284[0x1C];
};

struct System_140CFB240
{
    char pad0x0000[0x08];
    System_140CFB240* pNext;        // 0x08 (link to the next system's link)
    char pad0x0010[0x238];
    int nEntries;                   // 0x248
    char pad0x024C[0x04];
    Entry_140CFB240* pEntries;      // 0x250
    char pad0x0258[0x934C];
    unsigned int nType;             // 0x95A4
};

struct Settings_0000000140CDA760;
struct Holder_0000000140CDA760 { void* pFirst; Settings_0000000140CDA760* pSettings; };

extern Holder_0000000140CDA760* g_00000001418A95B8;   // 0x00000001418A95B8

inline System_140CFB240* NextSystem_140CFB240(System_140CFB240* pSystem)
{
    System_140CFB240* pLink = pSystem->pNext;
    return pLink ? (System_140CFB240*)((char*)pLink - 8) : nullptr;
}

inline int FindEntry_140CFB240(unsigned long long nHandle64, Entry_140CFB240** ppEntry)
{
    unsigned int nHandle = (unsigned int)nHandle64;
    unsigned int nSerial = static_cast<unsigned short>(nHandle64);
    unsigned int nIndex = (nHandle >> 16) & 0xFFF;
    unsigned int nType = nHandle >> 28;
    if (nSerial != 0)
    {
        System_140CFB240* pHead = (System_140CFB240*)g_00000001418A95B8->pFirst;
        for (System_140CFB240* pSystem = NextSystem_140CFB240(pHead); pSystem != pHead; pSystem = NextSystem_140CFB240(pSystem))
        {
            if (pSystem->nType == nType)
            {
                Entry_140CFB240* pEntries = pSystem->pEntries;
                if (pEntries == nullptr)
                    return 0x4F;
                if ((int)nIndex >= pSystem->nEntries)
                    return 0x24;
                Entry_140CFB240* pEntry = &pEntries[nIndex];
                if (nSerial != 0xFFFF && pEntry->nHandle != nHandle)
                    return (unsigned int)((pEntry->nHandle & 0xFFFF) - nSerial) >= 2 ? 0xB : 0x24;
                *ppEntry = pEntry;
                return 0;
            }
        }
    }
    return 0x24;
}

static inline int SetKeys_140CFC9C0(Entry_140CFB240* pEntry, const Key_140CFC9C0* pKeys, int nKeys)
{
    long long nCount = nKeys;
    if (nKeys < 0)
        return 0x25;
    if (pKeys && (unsigned long long)nCount > 1)
    {
        long long i = 1;
        do
        {
            if (pKeys[i - 1].fTime >= pKeys[i].fTime)
                return 0x25;
            if (pKeys[i].fValue < 0.0f || pKeys[i].fValue > 1.0f)
                return 0x25;
        } while (++i < nCount);
    }
    pEntry->nFlags |= 0x10;
    pEntry->pKeys = pKeys;
    pEntry->nKeys = nKeys;
    return 0;
}

// Resolves the handle and sets its entry's key list; the keys need rising times and values in [0, 1].
// 0x0000000140CFC9C0
int sub_0000000140CFC9C0(unsigned long long nHandle, const Key_140CFC9C0* pKeys, int nKeys)
{
    Entry_140CFB240* pEntry;
    int nResult = FindEntry_140CFB240(nHandle, &pEntry);
    if (nResult != 0)
        return nResult;
    nResult = SetKeys_140CFC9C0(pEntry, pKeys, nKeys);
    return nResult;
}
