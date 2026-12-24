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
void sub_00000001406B48B0(List_1406B48B0* pThis);   // 0x00000001406B48B0

struct Message_141388C30
{
    void* pVtbl;                            // 0x00
    ProtoString_14132B2C0 text;                  // 0x08
    char unk0x18[0x30 - 0x18];
    unsigned int nFlags;                    // 0x30
    char unk0x34[0x38 - 0x34];
    char aRepeated[0x18];                   // 0x38
    ProtoString_14132B2C0* pName;                // 0x50
};

// 0x0000000141388C30
void sub_0000000141388C30(Message_141388C30* pMessage)
{
    if (static_cast<bool>((pMessage->nFlags >> 1) & 1) && pMessage->pName != g_0000000141CFBD30)
        pMessage->pName->Clear();

    sub_00000001406B48B0((List_1406B48B0*)pMessage->aRepeated);
    memset(&pMessage->nFlags, 0, sizeof(pMessage->nFlags));
    pMessage->text.Clear();
}
