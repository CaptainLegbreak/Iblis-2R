struct Desc_140FCB000
{
    void* pItems;
    int nCount;
    int nType;
};

struct Store_140FCB000
{
    unsigned char aUnknown00[0x30];
    unsigned char aItems[1];
};

struct Owner_140FCB000
{
    unsigned char aUnknown00[0x20];
    Store_140FCB000* pStore;
};

void sub_0000000140805AE0(void* pSource, void* pDest, int nCount);   // 0x0000000140805AE0
extern Store_140FCB000 g_0000000142091C90;   // 0x0000000142091C90

// 0x0000000140FCB000
bool sub_0000000140FCB000(Owner_140FCB000* pOwner, Desc_140FCB000* pDesc)
{
    if (pDesc->pItems && pDesc->nCount && pDesc->nType == 12)
    {
        Store_140FCB000* pStore = pOwner->pStore ? pOwner->pStore : &g_0000000142091C90;
        sub_0000000140805AE0(pDesc->pItems, pStore->aItems, pDesc->nCount);
        return true;
    }
    return false;
}
