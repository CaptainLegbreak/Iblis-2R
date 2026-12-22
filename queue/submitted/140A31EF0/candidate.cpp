struct View_140A31EF0;
struct Key_140A31EF0
{
    View_140A31EF0* pView;                        // 0x00
    unsigned long long nVersion;            // 0x08
};
struct Change_140A31EF0
{
    unsigned char nKind;                    // 0x00
    unsigned char nBefore;                  // 0x01
    unsigned char nAfter;                   // 0x02
    int nSubresource;                       // 0x04
};
struct Barrier_140A31EF0
{
    Key_140A31EF0 tKey;                           // 0x00
    Change_140A31EF0 tChange;                     // 0x10
};
inline Barrier_140A31EF0 MakeBarrier(View_140A31EF0* pView, unsigned char nKind, unsigned char nBefore, unsigned char nAfter, int nSubresource)
{
    Barrier_140A31EF0 tBarrier;
    tBarrier.tKey.pView = pView;
    tBarrier.tKey.nVersion = 0;
    tBarrier.tChange.nKind = nKind;
    tBarrier.tChange.nBefore = nBefore;
    tBarrier.tChange.nAfter = nAfter;
    tBarrier.tChange.nSubresource = nSubresource;
    return tBarrier;
}
struct Queue_140A30A60;
struct OverrideRecord_140A60560;
void sub_0000000140A60560(Queue_140A30A60* pQueue, const OverrideRecord_140A60560* pRequest);   // 0x0000000140A60560
void sub_0000000140A37810(char* pOuter);   // 0x0000000140A37810
extern const unsigned int g_00000001416708E0[];   // 0x00000001416708E0

// One subresource of a texture.
struct View_140A31EF0
{
    char aUnknown00[0x18];
    void* pResource;                        // 0x18
    char aUnknown20[4];
    unsigned int nKind : 4;                 // 0x24
    unsigned int nFormat : 8;
    unsigned int nUnknown12 : 20;
    char aUnknown28[4];
    unsigned int nSubresource;              // 0x2C

    unsigned char GetFormat() const { return (unsigned char)nFormat; }
};
// What happens to an attachment at the end of a pass.
enum StoreAction_140A31EF0 : unsigned char
{
    STORE_DISCARD = 0,
    STORE_KEEP = 1,
    STORE_RESOLVE = 2,
    STORE_KEEP_AND_RESOLVE = 3
};
struct Attachment_140A31EF0
{
    View_140A31EF0* pView;                        // 0x00
    unsigned char nState;                   // 0x08
    char aUnknown09[8];
    StoreAction_140A31EF0 nStore;                 // 0x11
    char aUnknown12[6];
    View_140A31EF0* pResolve;                     // 0x18
    char aUnknown20[9];
    StoreAction_140A31EF0 nStencilStore;          // 0x29
    char aUnknown2A[6];

    bool Resolves() const { return nStore == STORE_RESOLVE || nStore == STORE_KEEP_AND_RESOLVE; }
};
// The subresources to discard, as Direct3D 12 lays them out.
struct DiscardRegion_140A31EF0
{
    unsigned int NumRects;                  // 0x00
    const void* pRects;                     // 0x08
    unsigned int FirstSubresource;          // 0x10
    unsigned int NumSubresources;           // 0x14
};
struct CommandList_140A31EF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void ResolveSubresource(void* pTo, unsigned int nToSubresource, void* pFrom, unsigned int nFromSubresource, unsigned int nFormat);
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void DiscardResource(void* pResource, const DiscardRegion_140A31EF0* pRegion);
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void EndRenderPass();
};

// The format to resolve a depth texture in: that of its depth plane.
inline unsigned int GetResolveFormat(unsigned char nFormat)
{
    switch (nFormat)
    {
    case 0x83:
        return 0x38;
    case 0x84:
        return 0x29;
    case 0x85:
    case 0x86:
        return 0x2E;
    case 0x87:
        return 0x15;
    default:
        return g_00000001416708E0[nFormat];
    }
}

struct Barriers_140A31EF0
{
    char aUnknown00[8];
    unsigned long long nCount;              // 0x08
    char aUnknown10[8];
};
struct Context_140A31EF0
{
    char aUnknown000[0x10];
    CommandList_140A31EF0* pCommands;             // 0x010
    Barriers_140A31EF0 tBarriers;                 // 0x018
    char aUnknown030[0x30];
    CommandList_140A31EF0* pPassCommands;         // 0x060
    char aUnknown068[0x140];
    unsigned int nColors;                   // 0x1A8
    Attachment_140A31EF0 aColors[8];              // 0x1B0
    Attachment_140A31EF0 tDepth;                  // 0x330
    char aUnknown360[0x10];
    bool bDepth;                            // 0x370
    bool bNativePass;                       // 0x371

    void Flush()
    {
        if (tBarriers.nCount)
            sub_0000000140A37810((char*)this - 0x20);
    }
    void Transition(View_140A31EF0* pView, unsigned char nBefore, unsigned char nAfter)
    {
        Barrier_140A31EF0 tBarrier = MakeBarrier(pView, 8, nBefore, nAfter, -1);
        sub_0000000140A60560((Queue_140A30A60*)&tBarriers, (const OverrideRecord_140A60560*)&tBarrier);
    }
    void Discard(View_140A31EF0* pView)
    {
        DiscardRegion_140A31EF0 tRegion = {};
        tRegion.FirstSubresource = pView->nSubresource;
        tRegion.NumSubresources = 1;
        pCommands->DiscardResource(pView->pResource, &tRegion);
    }
    void EndPass();
};

// Ends the render pass. Where Direct3D doesn't run the pass itself, it resolves the attachments that ask for it, with
// the state changes around that, and discards the ones that needn't be kept.
// 0x0000000140A31EF0
void Context_140A31EF0::EndPass()
{
    if (bNativePass)
    {
        Flush();
        pPassCommands->EndRenderPass();
    }
    else
    {
        for (unsigned int i = 0; i < nColors; ++i)
        {
            const Attachment_140A31EF0& tColor = aColors[i];
            if (tColor.Resolves())
            {
                if (tColor.nState != 0xE)
                    Transition(tColor.pView, tColor.nState, 0xE);
            }
        }
        if (bDepth)
        {
            if (tDepth.Resolves())
            {
                if (tDepth.nState != 0xE)
                    Transition(tDepth.pView, tDepth.nState, 0xE);
            }
        }
        Flush();
        for (unsigned int i = 0; i < nColors; ++i)
        {
            const Attachment_140A31EF0& tColor = aColors[i];
            View_140A31EF0* const pView = tColor.pView;
            if (tColor.Resolves())
            {
                View_140A31EF0* const pResolve = tColor.pResolve;
                pCommands->ResolveSubresource(pResolve->pResource, pResolve->nSubresource, pView->pResource, pView->nSubresource, g_00000001416708E0[pResolve->GetFormat()]);
                if (tColor.nState != 0xE)
                    Transition(tColor.pView, 0xE, tColor.nState);
            }
            if (tColor.nStore == STORE_DISCARD)
                Discard(pView);
        }
        if (bDepth)
        {
            View_140A31EF0* const pView = tDepth.pView;
            if (tDepth.Resolves())
            {
                View_140A31EF0* const pResolve = tDepth.pResolve;
                pCommands->ResolveSubresource(pResolve->pResource, pResolve->nSubresource, pView->pResource, pView->nSubresource, GetResolveFormat(pResolve->GetFormat()));
                if (tDepth.nState != 0xE)
                    Transition(tDepth.pView, 0xE, tDepth.nState);
            }
            if (tDepth.nStore == STORE_DISCARD && tDepth.nStencilStore == STORE_DISCARD)
                Discard(pView);
        }
    }
    nColors = 0;
    bDepth = false;
}
