extern "C" void* memset(void* pDst, int nVal, unsigned long long nSize);
#pragma intrinsic(memset)

struct Item_1407245B0;

struct List_1407245B0
{
    Item_1407245B0** ppItems;
    int nCount;
};

struct Owner_1413C3E90
{
    void* pHeader;
    char* pBuffer;
    unsigned long long nLength;
    char _pad18[0x30 - 0x18];
    int nCount;
    char _pad34[0x38 - 0x34];
    List_1407245B0 tList;
};

void sub_00000001407245B0(List_1407245B0* pThis);   // 0x00000001407245B0

// 0x00000001413C3E90
void sub_00000001413C3E90(Owner_1413C3E90* pOwner)
{
    sub_00000001407245B0(&pOwner->tList);
    memset(&pOwner->nCount, 0, sizeof(pOwner->nCount));
    pOwner->pBuffer[0] = 0;
    pOwner->nLength = 0;
}
