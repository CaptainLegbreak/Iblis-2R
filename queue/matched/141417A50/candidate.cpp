extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct ProtoString_1413B9650
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08

    void Clear()
    {
        pData[0] = '\0';
        nSize = 0;
    }
};

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct List_1407245B0;
void sub_00000001407245B0(List_1407245B0* pThis);   // 0x00000001407245B0

struct Message_141417A50
{
    void* pVtbl;                            // 0x00
    ProtoString_1413B9650 text;                  // 0x08
    char unk0x18[0x30 - 0x18];
    unsigned int nFlags;                    // 0x30
    char unk0x34[0x38 - 0x34];
    char aRepeated[0x18];                   // 0x38
    ProtoString_1413B9650* pName;                // 0x50
};

// 0x0000000141417A50
void sub_0000000141417A50(Message_141417A50* pMessage)
{
    if (static_cast<bool>((pMessage->nFlags >> 1) & 1) && pMessage->pName != g_0000000141DEAF58)
        pMessage->pName->Clear();

    sub_00000001407245B0((List_1407245B0*)pMessage->aRepeated);
    memset(&pMessage->nFlags, 0, sizeof(pMessage->nFlags));
    pMessage->text.Clear();
}
