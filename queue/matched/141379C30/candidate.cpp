extern "C" void* memset(void* pDst, int nVal, unsigned long long nSize);
#pragma intrinsic(memset)

struct Item_1406B48B0;

struct List_1406B48B0
{
    Item_1406B48B0** ppItems;
    int nCount;
};

struct Owner_141379C30
{
    void* pHeader;
    char* pBuffer;
    unsigned long long nLength;
    char _pad18[0x30 - 0x18];
    int nCount;
    char _pad34[0x38 - 0x34];
    List_1406B48B0 tList;
    char _pad48[0x50 - 0x48];
    int nState;
};

void sub_00000001406B48B0(List_1406B48B0* pThis);   // 0x00000001406B48B0

// 0x0000000141379C30
void sub_0000000141379C30(Owner_141379C30* pOwner)
{
    pOwner->nState = 0;
    sub_00000001406B48B0(&pOwner->tList);
    memset(&pOwner->nCount, 0, sizeof(pOwner->nCount));
    pOwner->pBuffer[0] = 0;
    pOwner->nLength = 0;
}
