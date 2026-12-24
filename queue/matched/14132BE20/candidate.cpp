// Serializes a small lite message: field 1 (a 64-bit varint) and field 2 (a string) when present, then the unknown
// fields' raw bytes.
struct String_1406DCD20
{
    char* pData;               // 0x00
    unsigned long long nSize;  // 0x08
};

struct Message_14132BE20
{
    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }

    void* pVtbl;                         // 0x00
    char* pUnknownData;                  // 0x08
    int nUnknownSize;                    // 0x10
    char unk0x14[0x30 - 0x14];
    unsigned int nHasBits;               // 0x30
    char unk0x34[0x04];
    unsigned long long nValue;           // 0x38
    String_1406DCD20* pName;             // 0x40
};

void sub_00000001409F1D20(void* pTarget, int nValue);   // 0x00000001409F1D20
void sub_00000001409F1F00(void* pTarget, unsigned long long nValue);   // 0x00000001409F1F00
void sub_0000000140A02A20(int nField, const String_1406DCD20* pValue, void* pOutput);   // 0x0000000140A02A20
void sub_00000001409F1B30(void* pTarget, void* pData, int nSize);   // 0x00000001409F1B30

// 0x000000014132BE20
void sub_000000014132BE20(Message_14132BE20* pThis, void* pOutput)
{
    if (pThis->HasBit(0))
    {
        const unsigned long long nValue = pThis->nValue;
        sub_00000001409F1D20(pOutput, 8);
        sub_00000001409F1F00(pOutput, nValue);
    }
    if (pThis->HasBit(1))
        sub_0000000140A02A20(2, pThis->pName, pOutput);
    sub_00000001409F1B30(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
