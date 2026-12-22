struct Real_140D80350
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

struct Entry_140D80350
{
    char pad0x000[0x90];
    Real_140D80350* pReal;          // 0x90
    char pad0x098[0x78];
    unsigned int nHandle;           // 0x110
    unsigned int dwFlags;           // 0x114
    char pad0x118[0x188];
};

struct System_140D80350
{
    char pad0x0000[0x08];
    System_140D80350* pNext;        // 0x08 (link to the next system's link)
    char pad0x0010[0x238];
    int nEntries;                   // 0x248
    char pad0x024C[0x04];
    Entry_140D80350* pEntries;      // 0x250
    char pad0x0258[0x934C];
    unsigned int nType;             // 0x95A4
};

struct Settings_0000000140D5E9C0;
struct Holder_0000000140D5E9C0 { void* pFirst; Settings_0000000140D5E9C0* pSettings; };

extern Holder_0000000140D5E9C0* g_0000000141998658;   // 0x0000000141998658

inline System_140D80350* NextSystem_140D80350(System_140D80350* pSystem)
{
    System_140D80350* pLink = pSystem->pNext;
    return pLink ? (System_140D80350*)((char*)pLink - 8) : nullptr;
}

inline int FindEntry_140D80350(unsigned long long nHandle64, Entry_140D80350** ppEntry)
{
    unsigned int nHandle = (unsigned int)nHandle64;
    unsigned int nSerial = nHandle & 0xFFFF;
    unsigned int nIndex = (nHandle >> 16) & 0xFFF;
    unsigned int nType = nHandle >> 28;
    if (nSerial != 0)
    {
        System_140D80350* pHead = (System_140D80350*)g_0000000141998658->pFirst;
        for (System_140D80350* pSystem = NextSystem_140D80350(pHead); pSystem != pHead; pSystem = NextSystem_140D80350(pSystem))
        {
            if (pSystem->nType == nType)
            {
                Entry_140D80350* pEntries = pSystem->pEntries;
                if (pEntries == nullptr)
                    return 0x4F;
                if ((int)nIndex >= pSystem->nEntries)
                    return 0x24;
                Entry_140D80350* pEntry = &pEntries[nIndex];
                if (nSerial != 0xFFFF && pEntry->nHandle != nHandle)
                    return (unsigned int)((pEntry->nHandle & 0xFFFF) - nSerial) >= 2 ? 0xB : 0x24;
                *ppEntry = pEntry;
                return 0;
            }
        }
    }
    return 0x24;
}

static inline int GetValue_140D80350(Entry_140D80350* pEntry, int* pnValue, int nKind)
{
    if (!pnValue)
        return 0x25;
    if (!pEntry->pReal)
        return 0x24;
    return pEntry->pReal->GetValue(pnValue, nKind);
}

// Reads an int through the channel behind a handle (FMOD-style result codes: 0x24 bad handle); the value is cleared
// when the handle does not resolve.
// 0x0000000140D80350
int sub_0000000140D80350(unsigned long long nHandle, int* pnValue, int nKind)
{
    Entry_140D80350* pEntry;
    int nResult = FindEntry_140D80350(nHandle, &pEntry);
    if (nResult != 0)
    {
        if (pnValue)
            *pnValue = 0;
        return nResult;
    }
    nResult = GetValue_140D80350(pEntry, pnValue, nKind);
    return nResult;
}
