// Serializes a message with two optional 64-bit varint fields (fields 1 and 2), then any unknown fields.
struct UnknownNode_1411BB4B0
{
    void* p00;
    void* pValue;                                   // 0x08
};

struct UnknownRef_1411BB4B0
{
    UnknownNode_1411BB4B0* pNode;                   // 0x00

    void Forward(void* pOutput);   // 0x00000001409F2E00
};

struct Message_1411BB4B0
{
    void* p00;
    UnknownRef_1411BB4B0 tHandle;                   // 0x08
    unsigned int nHasBits;                          // 0x10
    char pad14[4];
    unsigned long long nFirst;                      // 0x18
    unsigned long long nSecond;                     // 0x20

    bool HasBit(int nBit) const { return (nHasBits >> nBit) & 1; }
};

void sub_00000001409F1D20(void* pTarget, int nValue);   // 0x00000001409F1D20
void sub_00000001409F1F00(void* pTarget, unsigned long long nValue);   // 0x00000001409F1F00

// 0x00000001411BB4B0
void sub_00000001411BB4B0(Message_1411BB4B0* pMessage, void* pOutput)
{
    if (pMessage->HasBit(0))
    {
        unsigned long long nValue = pMessage->nFirst;
        sub_00000001409F1D20(pOutput, 8);
        sub_00000001409F1F00(pOutput, nValue);
    }
    if (pMessage->HasBit(1))
    {
        unsigned long long nValue = pMessage->nSecond;
        sub_00000001409F1D20(pOutput, 0x10);
        sub_00000001409F1F00(pOutput, nValue);
    }
    if (pMessage->tHandle.pNode && pMessage->tHandle.pNode->pValue)
        pMessage->tHandle.Forward(pOutput);
}
