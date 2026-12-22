// 0x000000014101A300  evaluates a node over two input streams into an int output stream: for each element, the
// evaluator gets the first input and the square of the second, and writes back an int
struct sub_0000000140F0CDA0_Value
{
    int nValue;
};
extern sub_0000000140F0CDA0_Value g_0000000141EBB498;   // 0x0000000141EBB498

struct Stream_14101A300
{
    char* pData;                            // 0x00
    int nStride;                            // 0x08
    int nCount;                             // 0x0C
};

struct Query_14101A300
{
    float fValue;                           // 0x00
    int nResult;                            // 0x04
};

struct Evaluator_14101A300
{
    void sub_000000014101CFC0(const char* pInput, float fValue, Query_14101A300* pQuery);   // 0x000000014101CFC0
};

struct Kind_14101A300
{
    char pad00[8];
    sub_0000000140F0CDA0_Value tKind;       // 0x08
};

struct Holder_14101A300
{
    char pad00[8];
    Kind_14101A300* pKind;                  // 0x08
    char pad10[0x10];
    Evaluator_14101A300* pEvaluator;        // 0x20
};

struct Node_14101A300
{
    char pad00[0x18];
    Holder_14101A300* pHolder;              // 0x18
};

struct Ref_14101A300
{
    Node_14101A300* pNode;                  // 0x00
    void* pOwner;                           // 0x08
};

inline Evaluator_14101A300* GetEvaluator(const Ref_14101A300* pRef)
{
    if (!pRef || !pRef->pNode || !pRef->pOwner)
        return nullptr;
    Holder_14101A300* pHolder = pRef->pNode->pHolder;
    if (!pHolder || g_0000000141EBB498.nValue != pHolder->pKind->tKind.nValue)
        return nullptr;
    return pHolder->pEvaluator;
}

struct Cursor_14101A300
{
    const char* p;
    const Stream_14101A300* pStream;

    Cursor_14101A300(const Stream_14101A300* s) : p(s->pData), pStream(s) {}
    float Float() const { return *(const float*)p; }
    void Next() { p += (unsigned int)pStream->nCount; }
};

inline bool Run_14101A300(Stream_14101A300* pOut, Evaluator_14101A300* pEvaluator, const Stream_14101A300* pFirst, const Stream_14101A300* pSecond)
{
    struct { char* v; } pDst = { pOut->pData };
    unsigned int nSize = pOut->nCount ? pOut->nCount * pOut->nStride : 4;
    Cursor_14101A300 tA(pFirst);
    Cursor_14101A300 tB(pSecond);
    for (char* pEnd = pDst.v + nSize; pDst.v < pEnd; pDst.v += 4)
    {
        struct { float v; } f = { tB.Float() };
        struct { Query_14101A300 v; } tQuery;
        tQuery.v.nResult = 0;
        tQuery.v.fValue = f.v * f.v;
        pEvaluator->sub_000000014101CFC0(tA.p, f.v, &tQuery.v);
        *(int*)pDst.v = tQuery.v.nResult;
        tA.Next();
        tB.Next();
    }
    return true;
}

// 0x000000014101A300
bool sub_000000014101A300(Stream_14101A300* pOut, const Ref_14101A300* pRef, const Stream_14101A300* pFirst, const Stream_14101A300* pSecond)
{
    Evaluator_14101A300* pEvaluator = GetEvaluator(pRef);
    if (!pEvaluator)
        return false;
    return Run_14101A300(pOut, pEvaluator, pFirst, pSecond);
}
