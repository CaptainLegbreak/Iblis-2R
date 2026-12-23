struct ProtoString_1413B9650
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
};

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct List_1407245B0;
void sub_00000001407245B0(List_1407245B0* pThis);   // 0x00000001407245B0

struct Message_1413F64E0
{
    void* pVtable;                      // 0x00
    char* pUnknownData;                 // 0x08
    unsigned long long nUnknownSize;    // 0x10
    char pad18[0x18];                   // 0x18
    unsigned int nHasBits;              // 0x30
    void* aRepeated38[3];               // 0x38
    ProtoString_1413B9650* pName;       // 0x50
    int nValue58;                       // 0x58
};

// Clears the message: the scalar and name fields, the repeated field, the has-bits and the unknown fields.
// 0x00000001413F64E0
void sub_00000001413F64E0(Message_1413F64E0* pMessage)
{
    if (pMessage->nHasBits & 5)
    {
        pMessage->nValue58 = 0;
        if ((bool)((pMessage->nHasBits >> 2) & 1))
        {
            ProtoString_1413B9650* pName = pMessage->pName;
            if (pName != g_0000000141DEAF58)
            {
                pName->pData[0] = 0;
                pName->nSize = 0;
            }
        }
    }
    sub_00000001407245B0((List_1407245B0*)pMessage->aRepeated38);
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->pUnknownData[0] = 0;
    pMessage->nUnknownSize = 0;
}
