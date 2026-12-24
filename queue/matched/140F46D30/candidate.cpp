struct Desc_140F46D30
{
    void* pItems;
    int nCount;
    int nType;
};

struct Store_140F46D30
{
    unsigned char aUnknown00[0x30];
    unsigned char aItems[1];
};

struct Owner_140F46D30
{
    unsigned char aUnknown00[0x20];
    Store_140F46D30* pStore;
};

void sub_00000001407949C0(unsigned int* pDest, const unsigned int* pPattern, unsigned int nCount);   // 0x00000001407949C0
extern Store_140F46D30 g_0000000141FA2680;   // 0x0000000141FA2680

// 0x0000000140F46D30
bool sub_0000000140F46D30(Owner_140F46D30* pOwner, Desc_140F46D30* pDesc)
{
    if (pDesc->pItems && pDesc->nCount && pDesc->nType == 12)
    {
        Store_140F46D30* pStore = pOwner->pStore ? pOwner->pStore : &g_0000000141FA2680;
        sub_00000001407949C0((unsigned int*)pDesc->pItems, (const unsigned int*)pStore->aItems, pDesc->nCount);
        return true;
    }
    return false;
}
