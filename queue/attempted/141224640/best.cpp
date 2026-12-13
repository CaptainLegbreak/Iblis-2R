struct Entry_141224640
{
    unsigned char aBytes[16];
};

struct Vector_141224640
{
    Entry_141224640* pData;
    unsigned long long nCount;
};

#pragma pack(push, 4)
struct Owner_141224640
{
    void* pUnknown00;
    Vector_141224640* pEntries;         // 0x08
    int nUsed;                          // 0x10
    unsigned char aUnknown14[0xC];
    int nCount20;                       // 0x20
    unsigned char aUnknown24[8];
    unsigned long long nValue2C;        // 0x2C
};
#pragma pack(pop)

void sub_0000000140A7D770(Entry_141224640* pEntry);   // 0x0000000140A7D770

// 0x0000000141224640
void sub_0000000141224640(Owner_141224640* pOwner)
{
    pOwner->nValue2C = 0;
    pOwner->nCount20 = 0;
    pOwner->nUsed = 0;
    Vector_141224640* pEntries = pOwner->pEntries;
    if (pEntries)
    {
        for (int i = 0; i < pEntries->nCount; ++i)
        {
            sub_0000000140A7D770(&pEntries->pData[i]);
            pEntries = pOwner->pEntries;
        }
        pEntries->nCount = 0;
    }
}
