// Resolves a handle (type in the top 4 bits, slot index in bits 16-27, serial in the low 16) to its system's slot and
// reads a value from it; on a failed lookup the output is cleared and the lookup's error code returned.

struct Source_140D815E0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot0A(); virtual void Slot0B();
    virtual void Slot0C(); virtual void Slot0D(); virtual void Slot0E(); virtual void Slot0F();
    virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13();
    virtual void Slot14(); virtual void Slot15(); virtual void Slot16(); virtual void Slot17();
    virtual void Slot18(); virtual void Slot19(); virtual void Slot1A(); virtual void Slot1B();
    virtual void Slot1C();
    virtual long long GetValue(int* pOut);   // 0xE8
};

struct Entry_140D7FA20
{
    char pad0x000[0x70];
    void* pData;                    // 0x70
    char pad0x078[0x18];
    Source_140D815E0* pSource;      // 0x90
    char pad0x098[0x78];
    unsigned int nHandle;           // 0x110
    char pad0x114[0x84];
    int nValue;                     // 0x198
    char pad0x19C[0x104];
};

struct System_140D7FA20
{
    char pad0x0000[0x08];
    System_140D7FA20* pNext;        // 0x08 (link to the next system's link)
    char pad0x0010[0x238];
    int nEntries;                   // 0x248
    char pad0x024C[0x04];
    Entry_140D7FA20* pEntries;      // 0x250
    char pad0x0258[0x934C];
    unsigned int nType;             // 0x95A4
};

struct Settings_0000000140D5E9C0;
struct Holder_0000000140D5E9C0 { void* pFirst; Settings_0000000140D5E9C0* pSettings; };

extern Holder_0000000140D5E9C0* g_0000000141998658;   // 0x0000000141998658

inline System_140D7FA20* NextSystem_140D7FA20(System_140D7FA20* pSystem)
{
    System_140D7FA20* pLink = pSystem->pNext;
    return pLink ? (System_140D7FA20*)((char*)pLink - 8) : nullptr;
}

inline int FindEntry_140D7FA20(unsigned int nHandle, Entry_140D7FA20** ppEntry, Entry_140D7FA20** ppEntries)
{
    unsigned int nSerial = nHandle & 0xFFFF;
    unsigned int nIndex = (nHandle >> 16) & 0xFFF;
    unsigned int nType = nHandle >> 28;
    if (nSerial != 0)
    {
        System_140D7FA20* pHead = (System_140D7FA20*)g_0000000141998658->pFirst;
        for (System_140D7FA20* pSystem = NextSystem_140D7FA20(pHead); pSystem != pHead; pSystem = NextSystem_140D7FA20(pSystem))
        {
            if (pSystem->nType == nType)
            {
                Entry_140D7FA20* pEntries = pSystem->pEntries;
                if (pEntries == nullptr)
                    return 0x4F;
                if ((int)nIndex >= pSystem->nEntries)
                    return 0x24;
                Entry_140D7FA20* pEntry = &pEntries[nIndex];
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

// 0x0000000140D815E0
int sub_0000000140D815E0(unsigned long long nHandle, int* pOut)
{
    Entry_140D7FA20* pEntry;
    Entry_140D7FA20* pEntries;
    int nResult = FindEntry_140D7FA20((unsigned int)nHandle, &pEntry, &pEntries);
    if (nResult != 0)
    {
        if (pOut)
            *pOut = 0;
    }
    else if (!pOut)
        nResult = 0x25;
    else
    {
        Source_140D815E0* pSource = pEntry->pSource;
        if (!pSource)
            nResult = 0x24;
        else
            nResult = (int)pSource->GetValue(pOut);
    }
    return nResult;
}
