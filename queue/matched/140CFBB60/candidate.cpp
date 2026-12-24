struct Entry_140CFBB60
{
    char pad0x000[0x110];
    unsigned int nHandle;           // 0x110
    char pad0x114[0x18C];
};

struct System_140CFBB60
{
    char pad0x0000[0x08];
    System_140CFBB60* pNext;        // 0x08 (link to the next system's link)
    char pad0x0010[0x238];
    int nEntries;                   // 0x248
    char pad0x024C[0x04];
    Entry_140CFBB60* pEntries;      // 0x250
    char pad0x0258[0x934C];
    unsigned int nType;             // 0x95A4
};

struct Settings_0000000140CDA760;
struct Holder_0000000140CDA760 { void* pFirst; Settings_0000000140CDA760* pSettings; };

extern Holder_0000000140CDA760* g_00000001418A95B8;   // 0x00000001418A95B8

inline System_140CFBB60* NextSystem_140CFBB60(System_140CFBB60* pSystem)
{
    System_140CFBB60* pLink = pSystem->pNext;
    return pLink ? (System_140CFBB60*)((char*)pLink - 8) : nullptr;
}

inline int FindEntry_140CFBB60(unsigned long long nHandle64, Entry_140CFBB60** ppEntry)
{
    const unsigned long long& nHandle64Ref = nHandle64;
    unsigned int nHandle = (unsigned int)nHandle64Ref;
    unsigned int nSerial = static_cast<unsigned short>(nHandle64Ref);
    unsigned int nIndex = (nHandle >> 16) & 0xFFF;
    unsigned int nType = nHandle >> 28;
    Entry_140CFBB60** const& ppEntryRef = ppEntry;
    if (nSerial != 0)
    {
        System_140CFBB60* pHead = (System_140CFBB60*)g_00000001418A95B8->pFirst;
        for (System_140CFBB60* pSystem = NextSystem_140CFBB60(pHead); pSystem != pHead; pSystem = NextSystem_140CFBB60(pSystem))
        {
            if (pSystem->nType == nType)
            {
                Entry_140CFBB60* pEntries = pSystem->pEntries;
                if (pEntries == nullptr)
                    return 0x4F;
                if ((int)nIndex >= pSystem->nEntries)
                    return 0x24;
                Entry_140CFBB60* pEntry = &pEntries[nIndex];
                if (nSerial != 0xFFFF && pEntry->nHandle != nHandle)
                    return (unsigned int)((pEntry->nHandle & 0xFFFF) - nSerial) >= 2 ? 0xB : 0x24;
                *ppEntryRef = pEntry;
                return 0;
            }
        }
    }
    return 0x24;
}

int sub_0000000140D153E0(Entry_140CFBB60* pEntry, float f1, float f2, float f3, float f4, float f5, float f6, float f7, float f8);   // 0x0000000140D153E0

// Resolve the channel handle before passing the eight values to the channel entry.
// 0x0000000140CFBB60
int sub_0000000140CFBB60(unsigned long long nHandle, float f1, float f2, float f3, float f4, float f5, float f6, float f7, float f8)
{
    Entry_140CFBB60* pEntry;
    int nError = FindEntry_140CFBB60(nHandle, &pEntry);
    if (nError != 0)
        return nError;
    return sub_0000000140D153E0(pEntry, f1, f2, f3, f4, f5, f6, f7, f8);
}
