// Writes a generated message: field 3 (a varint) and field 10 (a string) when present, then its raw unknown fields.
struct String_1406DCD20
{
    char* pData;               // 0x00
    unsigned long long nSize;  // 0x08
};

struct Message_14148C400
{
    void* pVtbl;                         // 0x00
    void* pUnknownData;                  // 0x08
    int nUnknownSize;                    // 0x10
    char unk0x14[0x1C];
    unsigned int nHasBits;               // 0x30
    char unk0x34[0x04];
    String_1406DCD20* pName;             // 0x38
    int nValue;                          // 0x40

    bool HasValue() const { return (nHasBits & 1) != 0; }
    bool HasName() const { return (nHasBits >> 1) & 1; }
};

void sub_00000001409F1D20(void* pTarget, int nValue);   // 0x00000001409F1D20
void sub_0000000140A02A20(int nField, const String_1406DCD20* pValue, void* pOutput);   // 0x0000000140A02A20
void sub_00000001409F1B30(void* pTarget, void* pData, int nSize);   // 0x00000001409F1B30

// 0x000000014148C400
void sub_000000014148C400(Message_14148C400* pThis, void* pOutput)
{
    if (pThis->HasValue())
    {
        const int nValue = pThis->nValue;
        sub_00000001409F1D20(pOutput, 0x18);
        sub_00000001409F1D20(pOutput, nValue);
    }
    if (pThis->HasName())
        sub_0000000140A02A20(10, pThis->pName, pOutput);
    sub_00000001409F1B30(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
