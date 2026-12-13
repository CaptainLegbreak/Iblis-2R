void sub_0000000140A7C5C0(int nField, void* pValue, void* pOutput);   // 0x0000000140A7C5C0
void sub_0000000140A6B840(void* pOutput, const char* pData, int nSize);   // 0x0000000140A6B840

struct Message_1413D0260
{
    void* pVtable;                      // 0x00
    char* pUnknownData;                 // 0x08
    int nUnknownSize;                   // 0x10
    char pad14[0x24];                   // 0x14
    void** ppItems;                     // 0x38
    int nItems;                         // 0x40
};

// Writes every item as field 1, then the unknown fields.
// 0x00000001413D0260
void sub_00000001413D0260(Message_1413D0260* pMessage, void* pOutput, void* pArg2, void* pArg3)
{
    for (int i = 0; i < pMessage->nItems; ++i)
        sub_0000000140A7C5C0(1, pMessage->ppItems[i], pOutput);
    sub_0000000140A6B840(pOutput, pMessage->pUnknownData, pMessage->nUnknownSize);
}
