extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct ProtoString_14132B2C0
{
    char* pData;
    long long nLength;
};

extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct Message_1413443C0
{
    void* pVtable;
    ProtoString_14132B2C0 tName;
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
    ProtoString_14132B2C0* pFieldA;
    ProtoString_14132B2C0* pFieldB;
};

// 0x00000001413443C0
void sub_00000001413443C0(Message_1413443C0* pMessage)
{
    if (pMessage->nHasBits & 3)
    {
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        if (pMessage->bHasFieldA)
        {
            ProtoString_14132B2C0* pString = pMessage->pFieldA;
            if (pString != pEmpty)
            {
                *pString->pData = 0;
                pString->nLength = 0;
            }
        }
        bool bHas = (pMessage->nHasBits >> 1) & 1;
        if (bHas)
        {
            ProtoString_14132B2C0* pString = pMessage->pFieldB;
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
