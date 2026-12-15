// Clear(): a generated message's clear with one string field and two 8-byte fields, then its unknown fields.
struct UnknownField_1411B1CA0
{
    void* p0;
    void* p8;
};
struct UnknownFields_1411B1CA0
{
    UnknownField_1411B1CA0* pData;   // 0x00, 0x10 bytes each
    unsigned long long nSize;        // 0x08
};
struct ProtoString_1413B9650
{
    char* pData;                     // 0x00
    unsigned long long nLength;      // 0x08
};
struct Message_1411B1CA0
{
    void* pVtbl;                                   // 0x00
    UnknownFields_1411B1CA0* pUnknownFields;       // 0x08
    unsigned int nHasBits;                         // 0x10
    ProtoString_1413B9650* pName;                       // 0x18
    unsigned long long nValue1;                    // 0x20
    unsigned long long nValue2;                    // 0x28
};
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
void sub_0000000140A7D770(UnknownField_1411B1CA0* pField);   // 0x0000000140A7D770

// 0x00000001411B1CA0
void sub_00000001411B1CA0(Message_1411B1CA0* pThis)
{
    if (pThis->nHasBits & 7)
    {
        memset(&pThis->nValue1, 0, sizeof(pThis->nValue1) + sizeof(pThis->nValue2));
        if (pThis->nHasBits & 1)
        {
            ProtoString_1413B9650* pName = pThis->pName;
            if (pName != g_0000000141DEAF58)
            {
                *pName->pData = 0;
                pName->nLength = 0;
            }
        }
    }
    memset(&pThis->nHasBits, 0, sizeof(pThis->nHasBits));
    if (pThis->pUnknownFields)
    {
        for (int i = 0; i < pThis->pUnknownFields->nSize; ++i)
            sub_0000000140A7D770(&pThis->pUnknownFields->pData[i]);
        pThis->pUnknownFields->nSize = 0;
    }
}
