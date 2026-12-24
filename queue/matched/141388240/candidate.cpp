extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct ProtoString_14132B2C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08

    void Clear()
    {
        pData[0] = '\0';
        nSize = 0;
    }
};

extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
struct List_1406B48B0;
void sub_00000001406B48B0(List_1406B48B0* pList);   // 0x00000001406B48B0

struct Message_141388240
{
    void* pVtbl;                            // 0x00
    ProtoString_14132B2C0 text;                  // 0x08
    char unk0x18[0x30 - 0x18];
    unsigned int nFlags;                    // 0x30
    char unk0x34[0x38 - 0x34];
    ProtoString_14132B2C0* pFirst;               // 0x38
    char aRepeatedFirst[0x18];              // 0x40
    char aRepeatedSecond[0x18];             // 0x58
    ProtoString_14132B2C0* pSecond;              // 0x70
};

// Clears the message: its two optional strings when set, both repeated fields, the has-bits and the text.
// 0x0000000141388240
void sub_0000000141388240(Message_141388240* pMessage)
{
    if (pMessage->nFlags & 9)
    {
        ProtoString_14132B2C0* pDefault = g_0000000141CFBD30;
        if (static_cast<bool>(pMessage->nFlags & 1) && pMessage->pFirst != pDefault)
            pMessage->pFirst->Clear();
        if (static_cast<bool>((pMessage->nFlags >> 3) & 1) && pMessage->pSecond != pDefault)
            pMessage->pSecond->Clear();
    }
    sub_00000001406B48B0((List_1406B48B0*)pMessage->aRepeatedFirst);
    sub_00000001406B48B0((List_1406B48B0*)pMessage->aRepeatedSecond);
    memset(&pMessage->nFlags, 0, sizeof(pMessage->nFlags));
    pMessage->text.Clear();
}
