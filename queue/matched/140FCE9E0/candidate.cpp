// Visits one repeated field: describes it (base, count, stride defaulting to 4, element kind 0x1f) and hands it to
// the shared walker with this kind's per-element callback.
struct FieldRef_140FCE9E0
{
    char* pBase;            // 0x00
    int nCount;             // 0x08
    int nStride;            // 0x0C, 0 means 4
};

struct FieldInfo_140FCE9E0
{
    char* pBase;            // 0x00
    int nCount;             // 0x08
    int nStride;            // 0x0C
    int nKind;              // 0x10

    FieldInfo_140FCE9E0(const FieldRef_140FCE9E0* pField, int nElementKind)
    {
        int nFieldStride = pField->nStride ? pField->nStride : 4;
        pBase = pField->pBase;
        nCount = pField->nCount;
        nStride = nFieldStride;
        nKind = nElementKind;
    }
};

struct Context_140FCE9E0;
struct Target_140FCE9E0;

typedef bool (*ElementFn_140FCE9E0)(Context_140FCE9E0* pContext, const FieldInfo_140FCE9E0* pInfo, int nFirst, int nLast, void* pOut);

struct Visitor_140FCE9E0
{
    ElementFn_140FCE9E0 pfnElement;
    int nFlags;
};

bool sub_0000000140FC9F70(Context_140FCE9E0* pContext, const FieldInfo_140FCE9E0* pInfo, int nFirst, int nLast, void* pOut);   // 0x0000000140FC9F70
// iblis: differs this unit passes the callback as a per-element visitor, so it needs its real parameters; the other unit only takes its address
void sub_0000000140FC9A00(Context_140FCE9E0* pContext, Target_140FCE9E0* pTarget, const FieldInfo_140FCE9E0& tInfo, Visitor_140FCE9E0 tVisitor);   // 0x0000000140FC9A00
// iblis: differs the majority declares (void*, int, Desc*, Callback); here the second argument is the target pointer passed through and the descriptor is taken by const reference

// 0x0000000140FCE9E0
void sub_0000000140FCE9E0(const FieldRef_140FCE9E0* pField, Context_140FCE9E0* pContext, Target_140FCE9E0* pTarget)
{
    FieldInfo_140FCE9E0 tInfo(pField, 0x1f);
    Visitor_140FCE9E0 tVisitor = { sub_0000000140FC9F70, 0 };
    sub_0000000140FC9A00(pContext, pTarget, tInfo, tVisitor);
}
