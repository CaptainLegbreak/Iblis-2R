// Clears a generated message: its string unless it is the shared empty string, its sub-message if it has one, its
// presence bits and its unknown fields.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct ProtoString_1413B9650
{
    char* pData;               // +0x00
    unsigned long long nSize;  // +0x08

    void Clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct sub_00000001413CD960_SubMessage;
void sub_00000001413CBB10(sub_00000001413CD960_SubMessage* pThis);   // 0x00000001413CBB10

struct sub_00000001413CD960_Message
{
    void* pVtbl;                                   // +0x00
    ProtoString_1413B9650 tUnknown;          // +0x08
    char unk0x18[0x18];
    unsigned int aHasBits[1];                      // +0x30

    bool HasBit(int nIndex) const
    {
        return ((aHasBits[nIndex / 32] >> (nIndex % 32)) & 1) != 0;
    }
    char unk0x34[0x04];
    ProtoString_1413B9650* pName;            // +0x38
    sub_00000001413CD960_SubMessage* pChild;       // +0x40
};

// 0x00000001413CD960
void sub_00000001413CD960(sub_00000001413CD960_Message* pThis)
{
    if (pThis->aHasBits[0] & 3)
    {
        if (pThis->HasBit(0))
        {
            if (pThis->pName != g_0000000141DEAF58)
                pThis->pName->Clear();
        }
        if (pThis->HasBit(1))
        {
            if (pThis->pChild)
                sub_00000001413CBB10(pThis->pChild);
        }
    }
    memset(pThis->aHasBits, 0, sizeof(pThis->aHasBits));
    pThis->tUnknown.Clear();
}
