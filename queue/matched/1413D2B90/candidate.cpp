extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct ProtoString_1413B9650
{
    char* pData;
    long long nLength;
};

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// iblis: differs legacy source spelling; ABI-identical to the verified type

struct Message_1413D2B90
{
    void* pVtable;
    ProtoString_1413B9650 tName;
    char aUnknown18[0x18];
    union
    {
        unsigned int nHasBits;
        struct
        {
            unsigned int bHasFieldA : 1;
            unsigned int bHasFieldB : 1;
        };
    };
    unsigned int nPad34;
    ProtoString_1413B9650* pFieldA;
    ProtoString_1413B9650* pFieldB;
};

// 0x00000001413D2B90
void sub_00000001413D2B90(Message_1413D2B90* pMessage)
{
    if (pMessage->nHasBits & 3)
    {
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        if (pMessage->bHasFieldA)
        {
            ProtoString_1413B9650* pString = pMessage->pFieldA;
            if (pString != pEmpty)
            {
                *pString->pData = 0;
                pString->nLength = 0;
            }
        }
        bool bHas = (pMessage->nHasBits >> 1) & 1;
        if (bHas)
        {
            ProtoString_1413B9650* pString = pMessage->pFieldB;
            if (pString != pEmpty)
            {
                *pString->pData = 0;
                pString->nLength = 0;
            }
        }
    }
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    *pMessage->tName.pData = 0;
    pMessage->tName.nLength = 0;
}
