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
void sub_00000001407245B0(List_1407245B0* pList);   // 0x00000001407245B0

struct Message_141417060
{
    void* pVtbl;                            // 0x00
    ProtoString_1413B9650 text;                  // 0x08
    char unk0x18[0x30 - 0x18];
    unsigned int nFlags;                    // 0x30
    char unk0x34[0x38 - 0x34];
    ProtoString_1413B9650* pFirst;               // 0x38
    char aRepeatedFirst[0x18];              // 0x40
    char aRepeatedSecond[0x18];             // 0x58
    ProtoString_1413B9650* pSecond;              // 0x70
};

// Clears the message: its two optional strings when set, both repeated fields, the has-bits and the text.
// 0x0000000141417060
void sub_0000000141417060(Message_141417060* pMessage)
{
    if (pMessage->nFlags & 9)
    {
        ProtoString_1413B9650* pDefault = g_0000000141DEAF58;
        if (static_cast<bool>(pMessage->nFlags & 1) && pMessage->pFirst != pDefault)
            pMessage->pFirst->Clear();
        if (static_cast<bool>((pMessage->nFlags >> 3) & 1) && pMessage->pSecond != pDefault)
            pMessage->pSecond->Clear();
    }
    sub_00000001407245B0((List_1407245B0*)pMessage->aRepeatedFirst);
    sub_00000001407245B0((List_1407245B0*)pMessage->aRepeatedSecond);
    memset(&pMessage->nFlags, 0, sizeof(pMessage->nFlags));
    pMessage->text.Clear();
}
