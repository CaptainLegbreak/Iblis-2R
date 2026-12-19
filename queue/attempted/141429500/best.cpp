struct String_14074CA20
{
    char* pData;               // 0x00
    unsigned long long nSize;  // 0x08
};

void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730
void sub_0000000140A7C5C0(int nField, const void* pMessage, void* pOutput);   // 0x0000000140A7C5C0
void sub_0000000140A6B840(void* pTarget, void* pData, int nSize);   // 0x0000000140A6B840

struct Message_141429500
{
    void* pVtbl;                         // 0x00
    char* pUnknownData;                  // 0x08
    int nUnknownSize;                    // 0x10
    char pad14[0x30 - 0x14];
    unsigned int nHasBits;               // 0x30
    char pad34[0x38 - 0x34];
    String_14074CA20* pName;             // 0x38
    String_14074CA20* pText;             // 0x40
    void** pItems;                       // 0x48
    int nItems;                          // 0x50

    bool HasBit(int nBit) const { return (nHasBits >> nBit) & 1; }
};

// Writes field 1 (string), each entry of field 3 (messages) and field 4 (string), then the unknown fields' raw bytes.
// 0x0000000141429500
void sub_0000000141429500(Message_141429500* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
        sub_0000000140A7C730(1, pThis->pName, pOutput);
    for (int i = 0; i < pThis->nItems; ++i)
        sub_0000000140A7C5C0(3, pThis->pItems[i], pOutput);
    if (pThis->HasBit(1))
        sub_0000000140A7C730(4, pThis->pText, pOutput);
    sub_0000000140A6B840(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
