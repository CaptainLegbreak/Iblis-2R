void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6B840(void* pOutput, void* pData, int nSize);   // 0x0000000140A6B840

// Writes a bool as a varint.
inline void WriteBool(void* pOutput, bool bValue)
{
    sub_0000000140A6BA30(pOutput, bValue ? 1 : 0);
}

struct Message_1413BEEE0
{
    void* pVtable;                      // 0x00
    void* pUnknownData;                 // 0x08
    int nUnknownSize;                   // 0x10
    char pad14[0x1C];                   // 0x14
    unsigned int nHasBits;              // 0x30
    char pad34[4];                      // 0x34
    bool bFirst;                        // 0x38
    bool bSecond;                       // 0x39

    bool HasBit(int nBit) const { return (nHasBits >> nBit) & 1; }
};

// Writes the two optional bool fields (1 and 2), then the unknown fields.
// 0x00000001413BEEE0
void sub_00000001413BEEE0(Message_1413BEEE0* pMessage, void* pOutput)
{
    if (pMessage->HasBit(0))
    {
        bool bValue = pMessage->bFirst;
        sub_0000000140A6BA30(pOutput, 8);
        WriteBool(pOutput, bValue);
    }
    if (pMessage->HasBit(1))
    {
        bool bValue = pMessage->bSecond;
        sub_0000000140A6BA30(pOutput, 0x10);
        WriteBool(pOutput, bValue);
    }
    sub_0000000140A6B840(pOutput, pMessage->pUnknownData, pMessage->nUnknownSize);
}
