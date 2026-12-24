struct Entry_140078AF0
{
    char pUnused00[0x28];
    int nTarget;
};
void* sub_000000014007A5A0(unsigned int nKey);   // 0x000000014007A5A0
void sub_000000014007A460(int nId);   // 0x000000014007A460
struct Handle1404C5EC0
{
    int nId;
};
struct Owner140479F40
{
    char pUnused00[0xB0E];
    unsigned char bDirty;
};
struct D2Object140479F40Strc
{
    void* pUnused00;
    Owner140479F40* pOwner;
};

// Takes the entry's handle out (moving the id in), marking the owner dirty; both temporary handles are released.
// 0x0000000140479F40
Handle1404C5EC0* sub_0000000140479F40(D2Object140479F40Strc* pObject, Handle1404C5EC0* pResult, Handle1404C5EC0* pSource)
{
    int nId = pSource->nId;
    pSource->nId = 0;
    pObject->pOwner->bDirty = 1;
    Entry_140078AF0* pEntry = ((Entry_140078AF0*)sub_000000014007A5A0(nId));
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
