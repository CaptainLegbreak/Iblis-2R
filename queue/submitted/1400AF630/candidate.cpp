struct Entry_140087940
{
    char pUnused00[0x28];
    int nTarget;
};
void* sub_00000001400893F0(unsigned int nId);   // 0x00000001400893F0
void sub_00000001400892B0(int nId);   // 0x00000001400892B0
struct Handle1404C5EC0
{
    int nId;
};
struct D2Object1400AF630Strc;
void sub_0000000140064FB0();   // 0x0000000140064FB0

// Takes the entry's handle out (moving the id in), telling the owner; both temporary handles are released.
// 0x00000001400AF630
Handle1404C5EC0* sub_00000001400AF630(D2Object1400AF630Strc* pObject, Handle1404C5EC0* pResult, Handle1404C5EC0* pSource)
{
    int nId = pSource->nId;
    pSource->nId = 0;
    sub_0000000140064FB0();   // its argument (pObject, still in rcx) was dropped by LTCG
    Entry_140087940* pEntry = (Entry_140087940*)sub_00000001400893F0(nId);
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
