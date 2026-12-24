extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);
struct ProtoString_14132B2C0
{
    char* pData;
    unsigned long long nSize;
    void Clear() { pData[0] = 0; nSize = 0; }
};
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct Message_00000001414932B0
{
    void* pVtable;
    ProtoString_14132B2C0 tUnknownFields;
    char pad18[0x30 - 0x18];
    unsigned int nHasBits;
    char pad34[4];
    ProtoString_14132B2C0* pName;
    long long nValue;
};

// 0x00000001414932B0
void sub_00000001414932B0(Message_00000001414932B0* pMessage)
{
    if (pMessage->nHasBits & 7)
    {
        memset(&pMessage->nValue, 0, sizeof(pMessage->nValue));
        if (pMessage->nHasBits & 1)
        {
            ProtoString_14132B2C0* pName = pMessage->pName;
            if (pName != g_0000000141CFBD30)
                pName->Clear();
        }
    }
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->tUnknownFields.Clear();
}
