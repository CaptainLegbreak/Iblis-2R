struct Entry_140078AF0
{
    char pUnused00[0x28];
    int nTarget;    // 0x28
};
void* sub_000000014007A5A0(unsigned int nId);   // 0x000000014007A5A0
void sub_000000014007A460(int nId);   // 0x000000014007A460
void sub_0000000140073650(int nEvent);   // 0x0000000140073650
// An owned id; destroying it releases the id.
struct Handle_14009DEC0
{
    int nId;    // 0x00

    Handle_14009DEC0() {}
    Handle_14009DEC0(Handle_14009DEC0&& tOther) : nId(tOther.nId) { tOther.nId = 0; }
    ~Handle_14009DEC0()
    {
        int nOld = nId;
        nId = 0;
        sub_000000014007A460(nOld);
    }
};

// The handle the source's entry forwards to (taken out of the entry), or an empty one.
inline Handle_14009DEC0 Resolve_14009DEC0(int nId)
{
    Handle_14009DEC0 tResult;
    Entry_140078AF0* pEntry = (Entry_140078AF0*)sub_000000014007A5A0(nId);
    if (!pEntry)
    {
        tResult.nId = 0;
    }
    else
    {
        int nTarget = pEntry->nTarget;
        pEntry->nTarget = 0;
        tResult.nId = nTarget;
        sub_000000014007A460(0);
    }
    return tResult;
}

struct Service_14009DEC0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual bool IsActive();        // +0x38
    virtual bool ShouldPause();     // +0x40
};

extern char g_0000000141935890;   // 0x0000000141935890
extern int g_0000000141C7906C;    // 0x0000000141C7906C
extern int g_0000000141DDF148;    // 0x0000000141DDF148

// Resolves the source handle to the handle its entry forwards to. When the service is idle it either pauses first
// (event 7) or, if no pause is wanted, hands the source handle back unchanged. The source handle is released.
// 0x000000014009DEC0
Handle_14009DEC0 sub_000000014009DEC0(Handle_14009DEC0 tSource)
{
    Service_14009DEC0* pService = reinterpret_cast<Service_14009DEC0*>(&g_0000000141935890);
    if (!pService->IsActive())
    {
        if (pService->ShouldPause())
        {
            sub_0000000140073650(7);
            int nId = tSource.nId;
            g_0000000141C7906C = 0;
            g_0000000141DDF148 = 1;
            return Resolve_14009DEC0(nId);
        }
        return static_cast<Handle_14009DEC0&&>(tSource);
    }
    return Resolve_14009DEC0(tSource.nId);
}
