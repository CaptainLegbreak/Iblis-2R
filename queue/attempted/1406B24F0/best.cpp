struct Entry_1401EEFF0
{
    void* pOwner;   // +0x00
    int nValue;     // +0x08
    int nExtra;     // +0x0C
};
struct Source_1401EEFF0
{
    Entry_1401EEFF0 sub_0000000140667940();   // 0x0000000140667940
};
struct Target_1406B24F0
{
    Entry_1401EEFF0 sub_0000000140667990();   // 0x0000000140667990
};
struct Widget_1406B24F0
{
    char pad00[0x30];
    Source_1401EEFF0* pSource;   // +0x30
    char pad38[0x1A];
    bool bUseSource;             // +0x52
    char pad53[0x1D];
    Entry_1401EEFF0 tEntry;      // +0x70
    char pad80[0x10];
    Target_1406B24F0* p90;       // +0x90
};
// 0x00000001406B24F0
bool sub_00000001406B24F0(Widget_1406B24F0* pWidget)
{
    Entry_1401EEFF0 tTarget = pWidget->p90->sub_0000000140667990();
    bool bResult = false;
    Entry_1401EEFF0 tEntry;
    if (pWidget->bUseSource != bResult)
    {
        Entry_1401EEFF0 tSource = pWidget->pSource->sub_0000000140667940();
        tEntry.nValue = tSource.nValue;
        tEntry.nExtra = tSource.nExtra;
    }
    else
        tEntry = pWidget->tEntry;
    if (tTarget.nExtra <= tEntry.nExtra)
        bResult = true;
    return bResult;
}
