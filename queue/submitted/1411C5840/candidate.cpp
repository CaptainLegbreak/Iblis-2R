// Serializes a message with two optional 64-bit fixed fields (fields 1 and 2), then any unknown fields.
struct UnknownNode_1411C5840
{
    void* p00;
    void* pValue;                                   // 0x08
};

struct UnknownRef_1411C5840
{
    UnknownNode_1411C5840* pNode;                   // 0x00

    void Forward(void* pOutput);   // 0x0000000140A6CB10
};

struct Message_1411C5840
{
    void* p00;
    UnknownRef_1411C5840 tHandle;                   // 0x08
    unsigned int nHasBits;                          // 0x10
    char pad14[4];
    unsigned long long nFirst;                      // 0x18
    unsigned long long nSecond;                     // 0x20

    bool HasBit(int nBit) const { return (nHasBits >> nBit) & 1; }
};

void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6B8F0(void* pTarget, unsigned long long nValue);   // 0x0000000140A6B8F0

// 0x00000001411C5840
void sub_00000001411C5840(Message_1411C5840* pMessage, void* pOutput)
{
    if (pMessage->HasBit(0))
    {
        unsigned long long nValue = pMessage->nFirst;
        sub_0000000140A6BA30(pOutput, 9);
        sub_0000000140A6B8F0(pOutput, nValue);
    }
    if (pMessage->HasBit(1))
    {
        unsigned long long nValue = pMessage->nSecond;
        sub_0000000140A6BA30(pOutput, 0x11);
        sub_0000000140A6B8F0(pOutput, nValue);
    }
    if (pMessage->tHandle.pNode && pMessage->tHandle.pNode->pValue)
        pMessage->tHandle.Forward(pOutput);
}
