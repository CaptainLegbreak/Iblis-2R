// Visits one repeated field: describes it (base, count, stride defaulting to 4, element kind 0x1f) and hands it to
// the shared walker with this kind's per-element callback.
struct FieldRef_140FCEBA0
{
    char* pBase;            // 0x00
    int nCount;             // 0x08
    int nStride;            // 0x0C, 0 means 4
};

struct FieldInfo_140FCEBA0
{
    char* pBase;            // 0x00
    int nCount;             // 0x08
    int nStride;            // 0x0C
    int nKind;              // 0x10

    FieldInfo_140FCEBA0(const FieldRef_140FCEBA0* pField, int nElementKind)
    {
        int nFieldStride = pField->nStride ? pField->nStride : 4;
        pBase = pField->pBase;
        nCount = pField->nCount;
        nStride = nFieldStride;
        nKind = nElementKind;
    }
};

struct Context_140FCEBA0;
struct Target_140FCEBA0;

typedef bool (*ElementFn_140FCEBA0)(Context_140FCEBA0* pContext, const FieldInfo_140FCEBA0* pInfo, int nFirst, int nLast, void* pOut);

struct Visitor_140FCEBA0
{
    ElementFn_140FCEBA0 pfnElement;
    int nFlags;
};

bool sub_0000000140FCA340(Context_140FCEBA0* pContext, const FieldInfo_140FCEBA0* pInfo, int nFirst, int nLast, void* pOut);   // 0x0000000140FCA340
// iblis: differs this unit passes the callback as a per-element visitor, so it needs its real parameters; the other unit only takes its address
void sub_0000000140FC9A00(Context_140FCEBA0* pContext, Target_140FCEBA0* pTarget, const FieldInfo_140FCEBA0& tInfo, Visitor_140FCEBA0 tVisitor);   // 0x0000000140FC9A00
// iblis: differs the majority declares (void*, int, Desc*, Callback); here the second argument is the target pointer passed through and the descriptor is taken by const reference

// 0x0000000140FCEBA0
void sub_0000000140FCEBA0(const FieldRef_140FCEBA0* pField, Context_140FCEBA0* pContext, Target_140FCEBA0* pTarget)
{
    FieldInfo_140FCEBA0 tInfo(pField, 0x1f);
    Visitor_140FCEBA0 tVisitor = { sub_0000000140FCA340, 0 };
    sub_0000000140FC9A00(pContext, pTarget, tInfo, tVisitor);
}
