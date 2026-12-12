extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);
struct String_00000001415218F0
{
    char* pData;
    unsigned long long nSize;
    void Clear() { pData[0] = 0; nSize = 0; }
};
extern String_00000001415218F0* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Message_00000001415218F0
{
    void* pVtable;
    String_00000001415218F0 tUnknownFields;
    char pad18[0x30 - 0x18];
    unsigned int nHasBits;
    char pad34[4];
    String_00000001415218F0* pName;
    long long nValue;
};

// 0x00000001415218F0
void sub_00000001415218F0(Message_00000001415218F0* pMessage)
{
    if (pMessage->nHasBits & 7)
    {
        memset(&pMessage->nValue, 0, sizeof(pMessage->nValue));
        if (pMessage->nHasBits & 1)
        {
            String_00000001415218F0* pName = pMessage->pName;
            if (pName != g_0000000141DEAF58)
                pName->Clear();
        }
    }
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->tUnknownFields.Clear();
}
