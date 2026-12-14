// 0x00000001413DF500  serializes a message with two repeated sub-message fields (fields 1 and 2), then its
// unknown fields.

struct SubMessage_1413DF500
{
    virtual void vf00() = 0;
    virtual void vf08() = 0;
    virtual void vf10() = 0;
    virtual void vf18() = 0;
    virtual void vf20() = 0;
    virtual void vf28() = 0;
    virtual void vf30() = 0;
    virtual void vf38() = 0;
    virtual void vf40() = 0;
    virtual void SerializeWithCachedSizes(void* pOutput) = 0;   // 0x48
    virtual void vf50() = 0;
    virtual int GetCachedSize() = 0;                            // 0x58
};

struct Message_1413DF500
{
    void* pVtbl;                         // 0x00
    void* pUnknownData;                  // 0x08
    int nUnknownSize;                    // 0x10
    char unk0x14[0x38 - 0x14];
    SubMessage_1413DF500** pFirst;       // 0x38
    int nFirstCount;                     // 0x40
    char unk0x44[0x50 - 0x44];
    void** pSecond;                      // 0x50
    int nSecondCount;                    // 0x58
};

void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6B840(void* pTarget, void* pData, int nSize);   // 0x0000000140A6B840
void sub_0000000140A7C5C0(int nField, void* pMessage, void* pOutput);   // 0x0000000140A7C5C0

// 0x00000001413DF500
void sub_00000001413DF500(Message_1413DF500* pThis, void* pOutput)
{
    for (int i = 0; i < pThis->nFirstCount; ++i)
    {
        SubMessage_1413DF500* pItem = pThis->pFirst[i];
        sub_0000000140A6BA30(pOutput, 0xA);
        sub_0000000140A6BA30(pOutput, pItem->GetCachedSize());
        pItem->SerializeWithCachedSizes(pOutput);
    }
    for (int i = 0; i < pThis->nSecondCount; ++i)
        sub_0000000140A7C5C0(2, pThis->pSecond[i], pOutput);
    sub_0000000140A6B840(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
