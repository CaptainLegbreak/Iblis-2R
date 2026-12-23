extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct String_00000001413D3410 { char* pData; unsigned long long nSize; };
extern String_00000001413D3410* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Message_00000001413D3410
{
    void* pVtable;
    String_00000001413D3410 tUnknownFields;
    char pad18[0x30 - 0x18];
    unsigned int aHasBits[1];
    char pad34[4];
    String_00000001413D3410* pName;
    int nValue;
};

// 0x00000001413D3410
void sub_00000001413D3410(Message_00000001413D3410* pMessage)
{
    unsigned int nHasBits = pMessage->aHasBits[0];
    if (nHasBits & 3)
    {
        if (nHasBits & 1)
        {
            String_00000001413D3410* pName = pMessage->pName;
            if (pName != g_0000000141DEAF58)
            {
                pName->pData[0] = 0;
                pName->nSize = 0;
            }
        }
        pMessage->nValue = 0;
    }
    memset(pMessage->aHasBits, 0, sizeof(pMessage->aHasBits));
    pMessage->tUnknownFields.pData[0] = 0;
    pMessage->tUnknownFields.nSize = 0;
}
