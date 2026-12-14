extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct ProtoString_1413B9650
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
};
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Item_1407245B0;
struct List_1407245B0
{
    Item_1407245B0** ppItems;   // 0x00
    int nCount;                 // 0x08
};
void sub_00000001407245B0(List_1407245B0* pThis);   // 0x00000001407245B0

struct Message_1413DD730
{
    const void* pVtbl;                      // 0x00
    ProtoString_1413B9650 tUnknown;         // 0x08
    char _unk0x18[0x18];                    // 0x18
    union
    {
        unsigned int aHasBits[1];
        struct
        {
            unsigned int bFirst : 4;
            unsigned int bString : 1;
            unsigned int bRest : 27;
        } tHas;
    };                                      // 0x30
    char _unk0x34[0x04];                    // 0x34
    char aFirst[0x10];                      // 0x38
    ProtoString_1413B9650* pString;         // 0x48, has-bit 4
    char aSecond[0x10];                     // 0x50
    List_1407245B0 tList;                   // 0x60
    char _unk0x70[0x08];                    // 0x70
    long long n78;                          // 0x78
};

// Generated message Clear(): zeroes the scalar fields, empties the string and the repeated field, then the
// has-bits and the unknown fields.
// 0x00000001413DD730
void sub_00000001413DD730(Message_1413DD730* pThis)
{
    if (pThis->aHasBits[0] & 0xFF)
    {
        memset(pThis->aFirst, 0, sizeof(pThis->aFirst));
        memset(pThis->aSecond, 0, sizeof(pThis->aSecond));
        if (static_cast<bool>((pThis->aHasBits[0] >> 4) & 1))
        {
            ProtoString_1413B9650* pString = pThis->pString;
            if (pString != g_0000000141DEAF58)
            {
                pString->pData[0] = 0;
                pString->nSize = 0;
            }
        }
    }
    memset(&pThis->n78, 0, sizeof(pThis->n78));
    sub_00000001407245B0(&pThis->tList);
    memset(pThis->aHasBits, 0, sizeof(pThis->aHasBits));
    pThis->tUnknown.pData[0] = 0;
    pThis->tUnknown.nSize = 0;
}
