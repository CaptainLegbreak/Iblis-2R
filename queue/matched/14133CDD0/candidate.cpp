extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct ProtoString_14132B2C0 { char* pData; unsigned long long nSize; };
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct Message_000000014133CDD0
{
    void* pVtable;
    ProtoString_14132B2C0 tUnknownFields;
    char pad18[0x30 - 0x18];
    unsigned int aHasBits[1];
    char pad34[4];
    ProtoString_14132B2C0* pName;
    long long nValue;
};

// 0x000000014133CDD0
void sub_000000014133CDD0(Message_000000014133CDD0* pMessage)
{
    unsigned int nHasBits = pMessage->aHasBits[0];
    if (nHasBits & 3)
    {
        if (nHasBits & 1)
        {
            ProtoString_14132B2C0* pName = pMessage->pName;
            if (pName != g_0000000141CFBD30)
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
