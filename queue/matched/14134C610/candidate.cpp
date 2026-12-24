// Writes a small generated message: its name as field 1 when present, then its unknown fields as raw bytes.
struct sub_000000014134C610_String
{
    char* pData;               // +0x00
    unsigned long long nSize;  // +0x08
};

struct sub_000000014134C610_Message
{
    void* pVtbl;                                  // +0x00
    sub_000000014134C610_String tUnknown;         // +0x08
    char unk0x18[0x18];
    unsigned int nHasBits;                         // +0x30
    char unk0x34[0x04];
    sub_000000014134C610_String* pName;            // +0x38
};

void sub_0000000140A02A20(int nField, const sub_000000014134C610_String* pValue, void* pOutput);   // 0x0000000140A02A20
// iblis: differs the value is this message's string field, laid out locally
void sub_00000001409F1B30(void* pOutput, const char* pData, int nSize);   // 0x00000001409F1B30
// iblis: differs passes the raw bytes of the unknown-fields string

// 0x000000014134C610
void sub_000000014134C610(const sub_000000014134C610_Message* pThis, void* pOutput)
{
    if (pThis->nHasBits & 1)
        sub_0000000140A02A20(1, pThis->pName, pOutput);
    sub_00000001409F1B30(pOutput, pThis->tUnknown.pData, (int)pThis->tUnknown.nSize);
}
