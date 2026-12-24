struct Settings_077F30
{
    char pad0[0xC];
    unsigned int nFrame;                    // 0x0C
    char pad10[8];
    float f18;                              // 0x18
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448

struct Holder_0000000140076910;
Holder_0000000140076910* sub_0000000140076910();   // 0x0000000140076910
int sub_0000000140282080(Holder_0000000140076910* pHolder, int nAct, int nId, int nType, unsigned int nTick);   // 0x0000000140282080
struct Unit_14028FB60;
struct Target_14028FB60;
int sub_000000014028FB60(Unit_14028FB60* pUnit, const Target_14028FB60* pTarget);   // 0x000000014028FB60
struct D2UnitStrc;
int sub_000000014006D0B0(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nValue);   // 0x000000014006D0B0

struct Unit
{
    int type;                               // 0x00
    unsigned int classId;                   // 0x04
    int id;                                 // 0x08
    char aUnk0C[0x124 - 0x0C];
    unsigned int flags;                     // 0x124
};
struct Viewer_140106B10
{
    char pad000[0x12C];
    int nAct;                               // 0x12C
};
struct Filter_140106B10
{
    char pad000[0x1AF];
    bool bAllowHostile;                     // 0x1AF
    bool bCheckVisible;                     // 0x1B0
};

// Unit filter callback: accepts a unit flagged 8 and 4 that (when asked) is visible this tick, passes the viewer's
// check and, given a context unit, is friendly to it or allowed anyway.
// 0x0000000140106B10
int sub_0000000140106B10(Viewer_140106B10* pViewer, D2UnitStrc* pContext, Unit* pUnit, Filter_140106B10* pFilter)
// iblis: differs the callback's real argument types
{
    if (!pUnit)
        return 0;
    if (!((pUnit->flags >> 3) & 1))
        return 0;
    if (!((pUnit->flags >> 2) & 1))
        return 0;
    if (pFilter->bCheckVisible)
    {
        unsigned int nTick = g_0000000141D22448->nFrame / 40;
        int nType = pUnit->type;
        int nId = pUnit->id;
        int nAct = -1;
        if (pViewer)
            nAct = pViewer->nAct;
        Holder_0000000140076910* pHolder = sub_0000000140076910();
        if (!sub_0000000140282080(pHolder, nAct, nId, nType, nTick))
            return 0;
    }
    if (sub_000000014028FB60(reinterpret_cast<Unit_14028FB60*>(pViewer), reinterpret_cast<const Target_14028FB60*>(pUnit)))
        return 0;
    if (pContext && !sub_000000014006D0B0(pContext, reinterpret_cast<D2UnitStrc*>(pUnit), -1) && !pFilter->bAllowHostile)
        return 0;
    return 1;
}
