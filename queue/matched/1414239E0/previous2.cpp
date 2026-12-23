extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);
struct ProtoString_1413B9650
{
    char* pData;
    unsigned long long nSize;
    void Clear() { pData[0] = 0; nSize = 0; }
};
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// iblis: differs legacy source spelling; ABI-identical to the verified type
void sub_00000001407245B0(void* pField);   // 0x00000001407245B0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Message_1414239E0
{
    void* pVtable;
    ProtoString_1413B9650 tUnknownFields;   // 0x08
    char pad18[0x30 - 0x18];
    unsigned int nHasBits;             // 0x30
    char pad34[4];
    ProtoString_1413B9650* pName;           // 0x38
    char aRepeated40[0x18];            // 0x40
    char aRepeated58[0x18];            // 0x58
};

// Clears the message: its name, both repeated fields, the has-bits and unknown fields.
// 0x00000001414239E0
void sub_00000001414239E0(Message_1414239E0* pMessage)
{
    if (pMessage->nHasBits & 1)
    {
        ProtoString_1413B9650* pName = pMessage->pName;
        if (pName != g_0000000141DEAF58)
            pName->Clear();
    }
    sub_00000001407245B0(pMessage->aRepeated40);
    sub_00000001407245B0(pMessage->aRepeated58);
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->tUnknownFields.Clear();
}
