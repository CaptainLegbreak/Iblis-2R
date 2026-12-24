// 0x0000000140F96030  evaluates a node over two input streams into an int output stream: for each element, the
// evaluator gets the first input and the square of the second, and writes back an int
struct sub_0000000140E88A70_Value
{
    int nValue;
};
extern sub_0000000140E88A70_Value g_0000000141DCC0C4;   // 0x0000000141DCC0C4

struct Stream_140F96030
{
    char* pData;                            // 0x00
    int nStride;                            // 0x08
    int nCount;                             // 0x0C
};

struct Query_140F96030
{
    float fValue;                           // 0x00
    int nResult;                            // 0x04
};

struct Evaluator_140F96030
{
    void sub_0000000140F98CF0(const char* pInput, float fValue, Query_140F96030* pQuery);   // 0x0000000140F98CF0
};

struct Kind_140F96030
{
    char pad00[8];
    sub_0000000140E88A70_Value tKind;       // 0x08
};

struct Holder_140F96030
{
    char pad00[8];
    Kind_140F96030* pKind;                  // 0x08
    char pad10[0x10];
    Evaluator_140F96030* pEvaluator;        // 0x20
};

struct Node_140F96030
{
    char pad00[0x18];
    Holder_140F96030* pHolder;              // 0x18
};

struct Ref_140F96030
{
    Node_140F96030* pNode;                  // 0x00
    void* pOwner;                           // 0x08
};

inline Evaluator_140F96030* GetEvaluator(const Ref_140F96030* pRef)
{
    if (!pRef || !pRef->pNode || !pRef->pOwner)
        return nullptr;
    Holder_140F96030* pHolder = pRef->pNode->pHolder;
    if (!pHolder || g_0000000141DCC0C4.nValue != pHolder->pKind->tKind.nValue)
        return nullptr;
    return pHolder->pEvaluator;
}

struct Cursor_140F96030
{
    const char* p;
    const Stream_140F96030* pStream;

    Cursor_140F96030(const Stream_140F96030* s) : p(s->pData), pStream(s) {}
    float Float() const { return *(const float*)p; }
    void Next() { p += (unsigned int)pStream->nCount; }
};

inline bool Run_140F96030(Stream_140F96030* pOut, Evaluator_140F96030* pEvaluator, const Stream_140F96030* pFirst, const Stream_140F96030* pSecond)
{
    struct { char* v; } pDst = { pOut->pData };
    unsigned int nSize = pOut->nCount ? pOut->nCount * pOut->nStride : 4;
    Cursor_140F96030 tA(pFirst);
    Cursor_140F96030 tB(pSecond);
    for (char* pEnd = pDst.v + nSize; pDst.v < pEnd; pDst.v += 4)
    {
        struct { float v; } f = { tB.Float() };
        struct { Query_140F96030 v; } tQuery;
        tQuery.v.nResult = 0;
        tQuery.v.fValue = f.v * f.v;
        pEvaluator->sub_0000000140F98CF0(tA.p, f.v, &tQuery.v);
        *(int*)pDst.v = tQuery.v.nResult;
        tA.Next();
        tB.Next();
    }
    return true;
}

// 0x0000000140F96030
bool sub_0000000140F96030(Stream_140F96030* pOut, const Ref_140F96030* pRef, const Stream_140F96030* pFirst, const Stream_140F96030* pSecond)
{
    Evaluator_140F96030* pEvaluator = GetEvaluator(pRef);
    if (!pEvaluator)
        return false;
    return Run_140F96030(pOut, pEvaluator, pFirst, pSecond);
}
