extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);
#pragma intrinsic(memset)

struct ProtoString_14132B2C0
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
};
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

inline void ClearString(ProtoString_14132B2C0* pString)
{
    pString->pData[0] = 0;
    pString->nSize = 0;
}

struct Item_1413985F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
};

struct Message_1413985F0
{
    void* pVtable;                           // 0x00
    ProtoString_14132B2C0 tUnknownFields;         // 0x08
    char pad18[0x18];
    unsigned int nHasBits;                   // 0x30
    int nCachedSize;                         // 0x34
    ProtoString_14132B2C0* pName;                 // 0x38
    Item_1413985F0** ppItems;                // 0x40
    int nItems;                              // 0x48
    char pad4C[0xC];
    int n58;                                 // 0x58
};

// Clears a lite message: the name string (unless it is the shared empty string) and an int, every element of the
// repeated message field (each through its virtual Clear) and its size, the has-bits, then the unknown-fields string.
// 0x00000001413985F0
void sub_00000001413985F0(Message_1413985F0* pMessage)
{
    if (pMessage->nHasBits & 3)
    {
        if ((pMessage->nHasBits & 1) != 0)
        {
            ProtoString_14132B2C0* pName = pMessage->pName;
            if (pName != g_0000000141CFBD30)
                ClearString(pName);
        }
        pMessage->n58 = 0;
    }
    for (int i = 0; i < pMessage->nItems; ++i)
        pMessage->ppItems[i]->Clear();
    pMessage->nItems = 0;
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    ClearString(&pMessage->tUnknownFields);
}
