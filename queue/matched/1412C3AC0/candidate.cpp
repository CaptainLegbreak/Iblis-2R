// 0x00000001412C3AC0  lane 2r-djd1
// Serializes a message with two optional floats (fields 1 and 2), then any unknown fields.
// Same shape as 0x1407548C0, with a second float; the has-bits are read as a shifted bit test.

struct UnknownNode_1412C3AC0
{
    void* p00;
    void* pValue;                                   // 0x08
};

struct UnknownRef_1412C3AC0
{
    UnknownNode_1412C3AC0* pNode;               // 0x00

    void Forward(void* pOutput);   // 0x0000000140A6CB10
};

struct Message_1412C3AC0
{
    void* p00;
    UnknownRef_1412C3AC0 tHandle;            // 0x08
    unsigned int nHasBits;                          // 0x10
    char pad0x14[4];
    float fFirst;                                   // 0x18
    float fSecond;                                  // 0x1C

    bool HasBit(int nBit) const { return (nHasBits >> nBit) & 1; }
};

void sub_0000000140A7C520(int nMode, float fValue, void* pArg);   // 0x0000000140A7C520

// 0x00000001412C3AC0
void sub_00000001412C3AC0(Message_1412C3AC0* pMessage, void* pArg)
{
    if (pMessage->HasBit(0))
        sub_0000000140A7C520(1, pMessage->fFirst, pArg);
    if (pMessage->HasBit(1))
        sub_0000000140A7C520(2, pMessage->fSecond, pArg);
    if (pMessage->tHandle.pNode && pMessage->tHandle.pNode->pValue)
        pMessage->tHandle.Forward(pArg);
}
