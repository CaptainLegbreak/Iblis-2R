extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);
#pragma intrinsic(memset)
struct ProtoString_1413B9650
{
    char* pData;
    unsigned long long nSize;
    void Clear() { pData[0] = 0; nSize = 0; }
};
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct Item_1407245B0;
struct List_1407245B0
{
    Item_1407245B0** ppItems;
    int nCount;
};
void sub_00000001407245B0(List_1407245B0* pThis);   // 0x00000001407245B0

struct Message_000000014151B350
{
    void* pVtable;
    ProtoString_1413B9650 tUnknownFields;
    char pad18[0x30 - 0x18];
    unsigned int nHasBits;
    char pad34[4];
    ProtoString_1413B9650* pName;
    long long aValues[2];
    long long nCount;
    List_1407245B0 tRepeated;
};

// Message Clear(): resets the set fields to their defaults, empties the repeated field and the unknown fields.
// 0x000000014151B350
void sub_000000014151B350(Message_000000014151B350* pMessage)
{
    if (pMessage->nHasBits & 0x2f)
    {
        memset(pMessage->aValues, 0, sizeof(pMessage->aValues));
        if (pMessage->nHasBits & 1)
        {
            ProtoString_1413B9650* pName = pMessage->pName;
            if (pName != g_0000000141DEAF58)
                pName->Clear();
        }
        pMessage->nCount = 1;
    }
    sub_00000001407245B0(&pMessage->tRepeated);
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->tUnknownFields.Clear();
}
