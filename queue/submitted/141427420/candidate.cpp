extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);
#pragma intrinsic(memset)

struct ProtoString_1413B9650
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
};
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

inline void ClearString(ProtoString_1413B9650* pString)
{
    pString->pData[0] = 0;
    pString->nSize = 0;
}

struct Item_141427420
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
};

struct Message_141427420
{
    void* pVtable;                           // 0x00
    ProtoString_1413B9650 tUnknownFields;         // 0x08
    char pad18[0x18];
    unsigned int nHasBits;                   // 0x30
    int nCachedSize;                         // 0x34
    ProtoString_1413B9650* pName;                 // 0x38
    Item_141427420** ppItems;                // 0x40
    int nItems;                              // 0x48
    char pad4C[0xC];
    int n58;                                 // 0x58
};

// Clears a lite message: the name string (unless it is the shared empty string) and an int, every element of the
// repeated message field (each through its virtual Clear) and its size, the has-bits, then the unknown-fields string.
// 0x0000000141427420
void sub_0000000141427420(Message_141427420* pMessage)
{
    if (pMessage->nHasBits & 3)
    {
        if ((pMessage->nHasBits & 1) != 0)
        {
            ProtoString_1413B9650* pName = pMessage->pName;
            if (pName != g_0000000141DEAF58)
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
