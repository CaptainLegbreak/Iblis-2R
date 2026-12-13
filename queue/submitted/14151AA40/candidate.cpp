// Writes a generated message: field 3 (a varint) and field 10 (a string) when present, then its raw unknown fields.
struct String_14074CA20
{
    char* pData;               // 0x00
    unsigned long long nSize;  // 0x08
};

struct Message_14151AA40
{
    void* pVtbl;                         // 0x00
    void* pUnknownData;                  // 0x08
    int nUnknownSize;                    // 0x10
    char unk0x14[0x1C];
    unsigned int nHasBits;               // 0x30
    char unk0x34[0x04];
    String_14074CA20* pName;             // 0x38
    int nValue;                          // 0x40

    bool HasValue() const { return (nHasBits & 1) != 0; }
    bool HasName() const { return (nHasBits >> 1) & 1; }
};

void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A7C730(int nField, const String_14074CA20* pValue, void* pOutput);   // 0x0000000140A7C730
void sub_0000000140A6B840(void* pTarget, void* pData, int nSize);   // 0x0000000140A6B840

// 0x000000014151AA40
void sub_000000014151AA40(Message_14151AA40* pThis, void* pOutput)
{
    if (pThis->HasValue())
    {
        const int nValue = pThis->nValue;
        sub_0000000140A6BA30(pOutput, 0x18);
        sub_0000000140A6BA30(pOutput, nValue);
    }
    if (pThis->HasName())
        sub_0000000140A7C730(10, pThis->pName, pOutput);
    sub_0000000140A6B840(pOutput, pThis->pUnknownData, pThis->nUnknownSize);
}
