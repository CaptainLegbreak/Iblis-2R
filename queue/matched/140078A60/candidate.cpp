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
struct D2Object140078A60Strc;
static int g_0000000141C792BC;   // 0x0000000141C792BC
// non-original: the flag gets internal linkage here, since link-time code generation knew that no pointer reaches it; a setter keeps the compiler from taking it for a constant (a helper: not compared).
void SetRecording_140078A60(int bOn) { g_0000000141C792BC = bOn; }
void sub_000000014009DB00();   // 0x000000014009DB00
void sub_00000001405E6730();   // 0x00000001405E6730

// Takes the entry's handle out (moving the id in), telling the owner; both temporary handles are released.
// 0x0000000140078A60
Handle1404C5EC0* sub_0000000140078A60(D2Object140078A60Strc* pObject, Handle1404C5EC0* pResult, Handle1404C5EC0* pSource)
{
    int nId = pSource->nId;
    pSource->nId = 0;
    if (g_0000000141C792BC)
        sub_000000014009DB00();
    sub_00000001405E6730();   // its argument (pObject, still in rcx) was dropped by LTCG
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
