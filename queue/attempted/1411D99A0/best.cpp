extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);
#pragma intrinsic(memset)

struct UnknownField_1411D99A0
{
    char aData[0x10];
};
void sub_0000000140A7D770(UnknownField_1411D99A0* pField);   // 0x0000000140A7D770

struct UnknownFields_1411D99A0
{
    UnknownField_1411D99A0* pFields;         // 0x00
    unsigned long long nCount;               // 0x08
};

// The unknown-field holder at +0x08 (inline clear).
struct Metadata_1411D99A0
{
    UnknownFields_1411D99A0* pFields;        // 0x00

    void ClearFallback()
    {
        for (int i = 0; i < pFields->nCount; ++i)
            sub_0000000140A7D770(&pFields->pFields[i]);
        pFields->nCount = 0;
    }

    void Clear()
    {
        if (pFields != 0)
            ClearFallback();
    }
};

struct Item_1411D99A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
};

struct Message_1411D99A0
{
    void* pVtable;                           // 0x00
    Metadata_1411D99A0 tMetadata;            // 0x08
    unsigned int nHasBits;                   // 0x10
    int nCachedSize;                         // 0x14
    Item_1411D99A0** ppItems;                // 0x18
    int nItems;                              // 0x20
    char pad24[0xC];
    int n30;                                 // 0x30
};

// Clears the message: a scalar at +0x30, every element of the repeated message field (each through its virtual Clear), the field's
// size, the has-bits, then the unknown fields.
// 0x00000001411D99A0
void sub_00000001411D99A0(Message_1411D99A0* pMessage, void* pUnused)
{
    pMessage->n30 = 0;
    for (int i = 0; i < pMessage->nItems; ++i)
        pMessage->ppItems[i]->Clear();
    pMessage->nItems = 0;
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->tMetadata.Clear();
}
