// Clears a generated message: its string unless it is the shared empty string, its sub-message if it has one, its
// presence bits and its unknown fields.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct ProtoString_14132B2C0
{
    char* pData;               // +0x00
    unsigned long long nSize;  // +0x08

    void Clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};

extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct Message_14133D650;
void sub_000000014133D650(Message_14133D650* pThis);   // 0x000000014133D650

struct sub_000000014133F190_Message
{
    void* pVtbl;                                   // +0x00
    ProtoString_14132B2C0 tUnknown;          // +0x08
    char unk0x18[0x18];
    unsigned int aHasBits[1];                      // +0x30

    bool HasBit(int nIndex) const
    {
        return ((aHasBits[nIndex / 32] >> (nIndex % 32)) & 1) != 0;
    }
    char unk0x34[0x04];
    ProtoString_14132B2C0* pName;            // +0x38
    Message_14133D650* pChild;       // +0x40
};

// 0x000000014133F190
void sub_000000014133F190(sub_000000014133F190_Message* pThis)
{
    if (pThis->aHasBits[0] & 3)
    {
        if (pThis->HasBit(0))
        {
            if (pThis->pName != g_0000000141CFBD30)
                pThis->pName->Clear();
        }
        if (pThis->HasBit(1))
        {
            if (pThis->pChild)
                sub_000000014133D650(pThis->pChild);
        }
    }
    memset(pThis->aHasBits, 0, sizeof(pThis->aHasBits));
    pThis->tUnknown.Clear();
}
