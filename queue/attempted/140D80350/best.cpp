struct Object_140D80350
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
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
    virtual int Query(void** ppOut, int nArg);   // 0xD0
};

struct Entry_140D80350
{
    char pad0x000[0x90];
    struct Object_140D80350* pObject;   // 0x090
    char pad0x098[0x78];
    unsigned int nHandle;           // 0x110
    char pad0x114[0x18C];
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

// Resolves the handle to its entry and forwards the query to the entry's object; on a bad handle the output
// is cleared and the handle error returned.
// 0x0000000140D80350
int sub_0000000140D80350(unsigned long long nHandle, void** ppOut, int nArg)
{
    Entry_140D80350* pEntry;
    int nError = FindEntry_140D80350(nHandle, &pEntry);
    if (nError != 0)
    {
        if (ppOut)
            *ppOut = nullptr;
        return nError;
    }
    if (!ppOut)
        return 0x25;
    Object_140D80350* pObject = pEntry->pObject;
    if (!pObject)
        return 0x24;
    return pObject->Query(ppOut, nArg);
}
