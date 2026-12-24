struct Real_140CFC080
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual int GetValue(int* pnValue, int nKind);     // +0xD0
};

struct Entry_140CFC080
{
    char pad0x000[0x90];
    Real_140CFC080* pReal;          // 0x90
    char pad0x098[0x78];
    unsigned int nHandle;           // 0x110
    unsigned int dwFlags;           // 0x114
    char pad0x118[0x188];
};

struct System_140CFC080
{
    char pad0x0000[0x08];
    System_140CFC080* pNext;        // 0x08 (link to the next system's link)
    char pad0x0010[0x238];
    int nEntries;                   // 0x248
    char pad0x024C[0x04];
    Entry_140CFC080* pEntries;      // 0x250
    char pad0x0258[0x934C];
    unsigned int nType;             // 0x95A4
};

struct Settings_0000000140CDA760;
struct Holder_0000000140CDA760 { void* pFirst; Settings_0000000140CDA760* pSettings; };

extern Holder_0000000140CDA760* g_00000001418A95B8;   // 0x00000001418A95B8

inline System_140CFC080* NextSystem_140CFC080(System_140CFC080* pSystem)
{
    System_140CFC080* pLink = pSystem->pNext;
    return pLink ? (System_140CFC080*)((char*)pLink - 8) : nullptr;
}

inline int FindEntry_140CFC080(unsigned long long nHandle64, Entry_140CFC080** ppEntry)
{
    unsigned int nHandle = (unsigned int)nHandle64;
    unsigned int nSerial = nHandle & 0xFFFF;
    unsigned int nIndex = (nHandle >> 16) & 0xFFF;
    unsigned int nType = nHandle >> 28;
    if (nSerial != 0)
    {
        System_140CFC080* pHead = (System_140CFC080*)g_00000001418A95B8->pFirst;
        for (System_140CFC080* pSystem = NextSystem_140CFC080(pHead); pSystem != pHead; pSystem = NextSystem_140CFC080(pSystem))
        {
            if (pSystem->nType == nType)
            {
                Entry_140CFC080* pEntries = pSystem->pEntries;
                if (pEntries == nullptr)
                    return 0x4F;
                if ((int)nIndex >= pSystem->nEntries)
                    return 0x24;
                Entry_140CFC080* pEntry = &pEntries[nIndex];
                if (nSerial != 0xFFFF && pEntry->nHandle != nHandle)
                    return (unsigned int)((pEntry->nHandle & 0xFFFF) - nSerial) >= 2 ? 0xB : 0x24;
                *ppEntry = pEntry;
                return 0;
            }
        }
    }
    return 0x24;
}

static inline int GetValue_140CFC080(Entry_140CFC080* pEntry, int* pnValue, int nKind)
{
    if (!pnValue)
        return 0x25;
    if (!pEntry->pReal)
        return 0x24;
    return pEntry->pReal->GetValue(pnValue, nKind);
}

// Reads an int through the channel behind a handle (FMOD-style result codes: 0x24 bad handle); the value is cleared
// when the handle does not resolve.
// 0x0000000140CFC080
int sub_0000000140CFC080(unsigned long long nHandle, int* pnValue, int nKind)
{
    Entry_140CFC080* pEntry;
    int nResult = FindEntry_140CFC080(nHandle, &pEntry);
    if (nResult != 0)
    {
        if (pnValue)
            *pnValue = 0;
        return nResult;
    }
    nResult = GetValue_140CFC080(pEntry, pnValue, nKind);
    return nResult;
}
