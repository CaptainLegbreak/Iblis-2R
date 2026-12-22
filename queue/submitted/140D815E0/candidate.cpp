struct Real_140D815E0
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
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual int GetValue(int* pnValue);     // +0xE8
};

struct Entry_140D815E0
{
    char pad0x000[0x90];
    Real_140D815E0* pReal;          // 0x90
    char pad0x098[0x78];
    unsigned int nHandle;           // 0x110
    unsigned int dwFlags;           // 0x114
    char pad0x118[0x188];
};

struct System_140D815E0
{
    char pad0x0000[0x08];
    System_140D815E0* pNext;        // 0x08 (link to the next system's link)
    char pad0x0010[0x238];
    int nEntries;                   // 0x248
    char pad0x024C[0x04];
    Entry_140D815E0* pEntries;      // 0x250
    char pad0x0258[0x934C];
    unsigned int nType;             // 0x95A4
};

struct Settings_0000000140D5E9C0;
struct Holder_0000000140D5E9C0 { void* pFirst; Settings_0000000140D5E9C0* pSettings; };

extern Holder_0000000140D5E9C0* g_0000000141998658;   // 0x0000000141998658

inline System_140D815E0* NextSystem_140D815E0(System_140D815E0* pSystem)
{
    System_140D815E0* pLink = pSystem->pNext;
    return pLink ? (System_140D815E0*)((char*)pLink - 8) : nullptr;
}

inline int FindEntry_140D815E0(unsigned long long nHandle64, Entry_140D815E0** ppEntry)
{
    unsigned int nHandle = (unsigned int)nHandle64;
    unsigned int nSerial = nHandle & 0xFFFF;
    unsigned int nIndex = (nHandle >> 16) & 0xFFF;
    unsigned int nType = nHandle >> 28;
    if (nSerial != 0)
    {
        System_140D815E0* pHead = (System_140D815E0*)g_0000000141998658->pFirst;
        for (System_140D815E0* pSystem = NextSystem_140D815E0(pHead); pSystem != pHead; pSystem = NextSystem_140D815E0(pSystem))
        {
            if (pSystem->nType == nType)
            {
                Entry_140D815E0* pEntries = pSystem->pEntries;
                if (pEntries == nullptr)
                    return 0x4F;
                if ((int)nIndex >= pSystem->nEntries)
                    return 0x24;
                Entry_140D815E0* pEntry = &pEntries[nIndex];
                if (nSerial != 0xFFFF && pEntry->nHandle != nHandle)
                    return (unsigned int)((pEntry->nHandle & 0xFFFF) - nSerial) >= 2 ? 0xB : 0x24;
                *ppEntry = pEntry;
                return 0;
            }
        }
    }
    return 0x24;
}

static inline int GetValue_140D815E0(Entry_140D815E0* pEntry, int* pnValue)
{
    if (!pnValue)
        return 0x25;
    if (!pEntry->pReal)
        return 0x24;
    return pEntry->pReal->GetValue(pnValue);
}

// Reads an int through the channel behind a handle (FMOD-style result codes: 0x24 bad handle); the value is cleared
// when the handle does not resolve.
// 0x0000000140D815E0
int sub_0000000140D815E0(unsigned long long nHandle, int* pnValue)
{
    Entry_140D815E0* pEntry;
    int nResult = FindEntry_140D815E0(nHandle, &pEntry);
    if (nResult != 0)
    {
        if (pnValue)
            *pnValue = 0;
        return nResult;
    }
    nResult = GetValue_140D815E0(pEntry, pnValue);
    return nResult;
}
