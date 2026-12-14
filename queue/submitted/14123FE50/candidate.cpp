// Serializes a message with two optional 64-bit varint fields (fields 1 and 2), then any unknown fields.
struct UnknownNode_14123FE50
{
    void* p00;
    void* pValue;                                   // 0x08
};

struct UnknownRef_14123FE50
{
    UnknownNode_14123FE50* pNode;                   // 0x00

    void Forward(void* pOutput);   // 0x0000000140A6CB10
};

struct Message_14123FE50
{
    void* p00;
    UnknownRef_14123FE50 tHandle;                   // 0x08
    unsigned int nHasBits;                          // 0x10
    char pad14[4];
    unsigned long long nFirst;                      // 0x18
    unsigned long long nSecond;                     // 0x20

    bool HasBit(int nBit) const { return (nHasBits >> nBit) & 1; }
};

void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6BC10(void* pTarget, unsigned long long nValue);   // 0x0000000140A6BC10

// 0x000000014123FE50
void sub_000000014123FE50(Message_14123FE50* pMessage, void* pOutput)
{
    if (pMessage->HasBit(0))
    {
        unsigned long long nValue = pMessage->nFirst;
        sub_0000000140A6BA30(pOutput, 8);
        sub_0000000140A6BC10(pOutput, nValue);
    }
    if (pMessage->HasBit(1))
    {
        unsigned long long nValue = pMessage->nSecond;
        sub_0000000140A6BA30(pOutput, 0x10);
        sub_0000000140A6BC10(pOutput, nValue);
    }
    if (pMessage->tHandle.pNode && pMessage->tHandle.pNode->pValue)
        pMessage->tHandle.Forward(pOutput);
}
