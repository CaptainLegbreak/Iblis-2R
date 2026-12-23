struct Entry_140087940
{
    char pUnused00[0x28];
    int nTarget;
};
void* sub_00000001400893F0(unsigned int nKey);   // 0x00000001400893F0
void sub_00000001400892B0(int nId);   // 0x00000001400892B0
struct Handle1404C5EC0
{
    int nId;
};
struct Owner1404C5EC0
{
    char pUnused00[0xB0F];
    unsigned char bDirty;
};
struct D2Object1404C5EC0Strc
{
    void* pUnused00;
    Owner1404C5EC0* pOwner;
};

// Takes the entry's handle out (moving the id in), marking the owner dirty; both temporary handles are released.
// 0x00000001404C5EC0
Handle1404C5EC0* sub_00000001404C5EC0(D2Object1404C5EC0Strc* pObject, Handle1404C5EC0* pResult, Handle1404C5EC0* pSource)
{
    int nId = pSource->nId;
    pSource->nId = 0;
    pObject->pOwner->bDirty = 1;
    Entry_140087940* pEntry = ((Entry_140087940*)sub_00000001400893F0(nId));
    if (!pEntry)
    {
        pResult->nId = 0;
    }
    else
    {
        int nTarget = pEntry->nTarget;
        pEntry->nTarget = 0;
        pResult->nId = nTarget;
        sub_00000001400892B0(0);
    }
    sub_00000001400892B0(nId);
    return pResult;
}
