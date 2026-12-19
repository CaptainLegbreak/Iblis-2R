// Returns the type descriptor built on first use: the two type ids, empty name, element size 4, and the
// callbacks (an empty manager and this getter).
int sub_00000001408B5400();   // 0x00000001408B5400
int sub_0000000140087430();   // 0x0000000140087430
// iblis: differs a folded do-nothing function used here as a callback slot

struct Span_140889FA0
{
    void* pFirst;
    unsigned long long nSecond;
};

struct Record_140889FA0
{
    int n0;
    int n4;
    Span_140889FA0 tSpan;
};

inline Span_140889FA0 EmptySpan_140889FA0()
{
    Span_140889FA0 tSpan;
    tSpan.pFirst = nullptr;
    tSpan.nSecond = 0;
    return tSpan;
}

#include <emmintrin.h>
struct Block_140889FA0 { __m128i v; };
struct Descriptor_140889FA0;
Descriptor_140889FA0* sub_0000000140889FA0();

struct Descriptor_140889FA0
{
    Record_140889FA0 tRecord;               // 0x00
    int n18;                                // 0x18
    Block_140889FA0 tSpan20;                 // 0x20
    unsigned long long nSize;               // 0x30
    int n38;                                // 0x38
    unsigned short n3C;                     // 0x3C
    unsigned short n3E;                     // 0x3E
    int n40;                                // 0x40
    unsigned short n44;                     // 0x44
    unsigned long long n48;                 // 0x48
    void* pfn50;                            // 0x50
    void* pfn58;                            // 0x58
    void* pfn60;                            // 0x60
    void* p68;                              // 0x68
    Block_140889FA0 tSpan70;                 // 0x70
    Block_140889FA0 tSpan80;                 // 0x80
    void* p90;                              // 0x90

    __forceinline Descriptor_140889FA0()
    {
        int n0 = sub_00000001408B5400();
        int n4 = sub_00000001408B5400();
        tRecord.n0 = n0;
        Span_140889FA0 tEmpty = EmptySpan_140889FA0();
        tRecord.n4 = n4;
        tRecord.tSpan = tEmpty;
        n18 = 0;
        tSpan20 = Block_140889FA0();
        nSize = 0x2d0;
        n38 = 0;
        n3C = 0;
        n3E = 1;
        n40 = 0;
        n44 = 0;
        n48 = 0;
        pfn50 = (void*)&sub_0000000140087430;
        pfn58 = (void*)&sub_0000000140889FA0;
        pfn60 = (void*)&sub_0000000140889FA0;
        p68 = nullptr;
        tSpan70 = Block_140889FA0();
        tSpan80 = Block_140889FA0();
        p90 = nullptr;
    }
};

Descriptor_140889FA0* sub_0000000140889FA0();

struct Info_140548C50;
struct Any_1408B9870;

typedef void* (*CastFn_1408B9870)(void* pData);

struct Link_140548C50
{
    void* pUnk00;                               // 0x00
    Link_140548C50* pNext;                      // 0x08
    Info_140548C50* (*pfnGetInfo)();            // 0x10
    CastFn_1408B9870 pfnCast;                   // 0x18
};

struct Info_140548C50
{
    int nUnk00;                                 // 0x00
    int nId;                                    // 0x04
    char aUnk08[0x60];                          // 0x08
    Link_140548C50* pChildren;                  // 0x68
};

Link_140548C50* sub_0000000140548C50(Record_140889FA0 tTarget, Info_140548C50* pInfo);   // 0x0000000140548C50
// iblis: differs the target type info is passed by value, which the ABI passes as a pointer to a copy

typedef void* (*Op_1408B9870)(int nOp, Any_1408B9870* pAny, void* pArg);

struct Any_1408B9870
{
    Op_1408B9870 pfnOp;                         // 0x00
    char aUnk08[0x18];                          // 0x08
    Info_140548C50* pNode;                      // 0x20
};

__forceinline int RecordId_1408B9870()
{
    sub_00000001408B5400();
    return sub_00000001408B5400();
}

struct TypeQuery_1408B9870
{
    int nKind;                                  // 0x00
    int nTypeId;                                // 0x04
    struct { void* p0; void* p8; } tData;       // 0x08
};


// 0x00000001408B9870
void* sub_00000001408B9870(Any_1408B9870* pThis)
{
    if (!pThis->pNode)
        return 0;
    Descriptor_140889FA0* pType = sub_0000000140889FA0();
    Record_140889FA0 tType = pType->tRecord;
    if (pThis->pNode->nId == tType.n4)
    {
        void* pResult = 0;
        TypeQuery_1408B9870 tInfo;
        tInfo.nKind = 0;
        tInfo.nTypeId = 0;
        tInfo.tData = {};
        pThis->pfnOp(8, pThis, &tInfo);
        if (tInfo.nTypeId == RecordId_1408B9870())
        {
            Op_1408B9870 pfnOp = pThis->pfnOp;
            pResult = pfnOp(4, pThis, 0);
        }
        return pResult;
    }
    Link_140548C50* pLink = sub_0000000140548C50(pType->tRecord, pThis->pNode);
    if (!pLink)
        return 0;
    CastFn_1408B9870 pfnCast = pLink->pfnCast;
    Op_1408B9870 pfnOp = pThis->pfnOp;
    return pfnCast(pfnOp(4, pThis, 0));
}
