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
struct D2Object1400878B0Strc;
extern int g_0000000141D684CC;   // 0x0000000141D684CC
void sub_00000001400AE880();   // 0x00000001400AE880
void sub_0000000140656060();   // 0x0000000140656060

// Takes the entry's handle out (moving the id in), telling the owner (and checking in first when the
// global flag is set); both temporary handles are released.
// 0x00000001400878B0
Handle1404C5EC0* sub_00000001400878B0(D2Object1400878B0Strc* pObject, Handle1404C5EC0* pResult, Handle1404C5EC0* pSource)
{
    int nId = pSource->nId;
    pSource->nId = 0;
    if (g_0000000141D684CC)
        sub_00000001400AE880();
    sub_0000000140656060();   // its argument (pObject, still in rcx) was dropped by LTCG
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
