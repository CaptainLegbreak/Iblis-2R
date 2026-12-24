// Visits one repeated field: describes it (base, count, stride defaulting to 4, element kind 0x19) and hands it to
// the shared walker with this kind's per-element callback.
struct FieldRef_140F4A940
{
    char* pBase;            // 0x00
    int nCount;             // 0x08
    int nStride;            // 0x0C, 0 means 4
};

struct FieldInfo_140F4A940
{
    char* pBase;            // 0x00
    int nCount;             // 0x08
    int nStride;            // 0x0C
    int nKind;              // 0x10

    FieldInfo_140F4A940(const FieldRef_140F4A940* pField, int nElementKind)
    {
        int nFieldStride = pField->nStride ? pField->nStride : 4;
        pBase = pField->pBase;
        nCount = pField->nCount;
        nStride = nFieldStride;
        nKind = nElementKind;
    }
};

struct Context_140F4A940;
struct Target_140F4A940;

typedef bool (*ElementFn_140F4A940)(Context_140F4A940* pContext, const FieldInfo_140F4A940* pInfo, int nFirst, int nLast, void* pOut);

struct Visitor_140F4A940
{
    ElementFn_140F4A940 pfnElement;
    int nFlags;
};

bool sub_0000000140F46150(Context_140F4A940* pContext, const FieldInfo_140F4A940* pInfo, int nFirst, int nLast, void* pOut);   // 0x0000000140F46150
// iblis: differs this unit passes the callback as a per-element visitor, so it needs its real parameters; the other unit only takes its address
void sub_0000000140F45730(Context_140F4A940* pContext, Target_140F4A940* pTarget, const FieldInfo_140F4A940& tInfo, Visitor_140F4A940 tVisitor);   // 0x0000000140F45730
// iblis: differs the majority declares (void*, int, Desc*, Callback); here the second argument is the target pointer passed through and the descriptor is taken by const reference

// 0x0000000140F4A940
void sub_0000000140F4A940(const FieldRef_140F4A940* pField, Context_140F4A940* pContext, Target_140F4A940* pTarget)
{
    FieldInfo_140F4A940 tInfo(pField, 0x19);
    Visitor_140F4A940 tVisitor = { sub_0000000140F46150, 0 };
    sub_0000000140F45730(pContext, pTarget, tInfo, tVisitor);
}
