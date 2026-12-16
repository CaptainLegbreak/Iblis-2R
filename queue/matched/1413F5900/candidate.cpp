struct ProtoString_1413B9650
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
};

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct List_1407245B0;
void sub_00000001407245B0(List_1407245B0* pRepeated);   // 0x00000001407245B0

struct Message_1413F5900
{
    void* pVtable;                      // 0x00
    char* pUnknownData;                 // 0x08
    unsigned long long nUnknownSize;    // 0x10
    char pad18[0x18];                   // 0x18
    unsigned int nHasBits;              // 0x30
    ProtoString_1413B9650* pName38;     // 0x38
    void* aRepeated40[3];               // 0x40
    int nValue58;                       // 0x58
    int nValue5C;                       // 0x5C
    ProtoString_1413B9650* pName60;     // 0x60
};

// Clears the message: the scalar and string fields, the repeated field, the has-bits and the unknown fields.
// 0x00000001413F5900
void sub_00000001413F5900(Message_1413F5900* pMessage)
{
    if (pMessage->nHasBits & 0x1b)
    {
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        pMessage->nValue58 = 1;
        if ((bool)((pMessage->nHasBits >> 1) & 1))
        {
            ProtoString_1413B9650* pName = pMessage->pName38;
            if (pName != pEmpty)
            {
                pName->pData[0] = 0;
                pName->nSize = 0;
            }
        }
        if ((bool)((pMessage->nHasBits >> 3) & 1))
        {
            ProtoString_1413B9650* pName = pMessage->pName60;
            if (pName != pEmpty)
            {
                pName->pData[0] = 0;
                pName->nSize = 0;
            }
        }
        pMessage->nValue5C = 0;
    }
    sub_00000001407245B0(reinterpret_cast<List_1407245B0*>(pMessage->aRepeated40));
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->pUnknownData[0] = 0;
    pMessage->nUnknownSize = 0;
}
