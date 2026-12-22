struct Entry_140087940
{
    char pUnused00[0x28];
    int nTarget;    // 0x28
};
void* sub_00000001400893F0(unsigned int nId);   // 0x00000001400893F0
void sub_00000001400892B0(int nId);   // 0x00000001400892B0
void sub_000000014007F750(int nEvent);   // 0x000000014007F750
// An owned id; destroying it releases the id.
struct Handle_1400AECD0
{
    int nId;    // 0x00

    Handle_1400AECD0() {}
    Handle_1400AECD0(Handle_1400AECD0&& tOther) : nId(tOther.nId) { tOther.nId = 0; }
    ~Handle_1400AECD0()
    {
        int nOld = nId;
        nId = 0;
        sub_00000001400892B0(nOld);
    }
};

// The handle the source's entry forwards to (taken out of the entry), or an empty one.
inline Handle_1400AECD0 Resolve_1400AECD0(int nId)
{
    Handle_1400AECD0 tResult;
    Entry_140087940* pEntry = (Entry_140087940*)sub_00000001400893F0(nId);
    if (!pEntry)
    {
        tResult.nId = 0;
    }
    else
    {
        int nTarget = pEntry->nTarget;
        pEntry->nTarget = 0;
        tResult.nId = nTarget;
        sub_00000001400892B0(0);
    }
    return tResult;
}

struct Service_1400AECD0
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

extern char g_0000000141A24A90;   // 0x0000000141A24A90
extern int g_0000000141D68298;    // 0x0000000141D68298
extern int g_0000000141ECE420;    // 0x0000000141ECE420

// Resolves the source handle to the handle its entry forwards to. When the service is idle it either pauses first
// (event 7) or, if no pause is wanted, hands the source handle back unchanged. The source handle is released.
// 0x00000001400AECD0
Handle_1400AECD0 sub_00000001400AECD0(Handle_1400AECD0 tSource)
{
    Service_1400AECD0* pService = reinterpret_cast<Service_1400AECD0*>(&g_0000000141A24A90);
    if (!pService->IsActive())
    {
        if (pService->ShouldPause())
        {
            sub_000000014007F750(7);
            int nId = tSource.nId;
            g_0000000141D68298 = 0;
            g_0000000141ECE420 = 1;
            return Resolve_1400AECD0(nId);
        }
        return static_cast<Handle_1400AECD0&&>(tSource);
    }
    return Resolve_1400AECD0(tSource.nId);
}
