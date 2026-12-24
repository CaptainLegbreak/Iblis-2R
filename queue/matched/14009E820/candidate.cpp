struct Entry_140078AF0
{
    char pUnused00[0x28];
    int nTarget;
};
void* sub_000000014007A5A0(unsigned int nId);   // 0x000000014007A5A0
void sub_000000014007A460(int nId);   // 0x000000014007A460
struct Handle1404C5EC0
{
    int nId;
};
struct D2Object14009E820Strc;
void sub_00000001400600B0();   // 0x00000001400600B0

// Takes the entry's handle out (moving the id in), telling the owner; both temporary handles are released.
// 0x000000014009E820
Handle1404C5EC0* sub_000000014009E820(D2Object14009E820Strc* pObject, Handle1404C5EC0* pResult, Handle1404C5EC0* pSource)
{
    int nId = pSource->nId;
    pSource->nId = 0;
    sub_00000001400600B0();   // its argument (pObject, still in rcx) was dropped by LTCG
    Entry_140078AF0* pEntry = (Entry_140078AF0*)sub_000000014007A5A0(nId);
    if (!pEntry)
    {
        pResult->nId = 0;
    }
    else
    {
        int nTarget = pEntry->nTarget;
        pEntry->nTarget = 0;
        pResult->nId = nTarget;
        sub_000000014007A460(0);
    }
    sub_000000014007A460(nId);
    return pResult;
}
