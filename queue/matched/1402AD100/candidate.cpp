// 0x00000001402AD100  fills a path-search context with the grid callbacks and runs the search

struct Unk1402ABBC0;
struct Owner1402ABAE0;
struct Owner_1402ABB50;

bool sub_00000001402ABBC0(Unk1402ABBC0* pThis, int nX, int nY);   // 0x00000001402ABBC0
bool sub_00000001402ABBF0(Unk1402ABBC0* pThis, int nX, int nY);   // 0x00000001402ABBF0
void sub_00000001402ABAE0(Owner1402ABAE0* pOwner, int nX, int nY);   // 0x00000001402ABAE0
void sub_00000001402ABB50(Owner_1402ABB50* pOwner, int nX, int nY);   // 0x00000001402ABB50
void sub_00000001402ABD90(Owner1402ABAE0* pOwner, int nX, int nY);   // 0x00000001402ABD90

struct Search_1402AD100
{
    char unk0x00[0x08];
    char aFirst[0x50];                      // 0x08
    char aSecond[0x50];                     // 0x58
    char aThird[0x10];                      // 0xA8
};

struct Owner_1402AD100
{
    char unk0x00[0x18];
    Search_1402AD100* pSearch;              // 0x18
};

struct Pair_1402AD100
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Context_1402AD100
{
    Owner_1402AD100* pOwner;                // 0x00
    void* pThird;                           // 0x08
    void* pFirst;                           // 0x10
    void* pSecond;                          // 0x18
    int nTarget;                            // 0x20
    int nBest;                              // 0x24
    int nStart;                             // 0x28
    struct { int nValue; } tSteps;          // 0x2C
    bool (*pfnIsBlocked)(Unk1402ABBC0*, int, int);      // 0x30
    bool (*pfnIsOpen)(Unk1402ABBC0*, int, int);         // 0x38
    Pair_1402AD100 tReserved;               // 0x40
    void (*pfnVisit)(Owner1402ABAE0*, int, int);        // 0x50
    void (*pfnMark)(Owner_1402ABB50*, int, int);        // 0x58
    void (*pfnFinish)(Owner1402ABAE0*, int, int);       // 0x60

    Context_1402AD100() : tSteps(), tReserved() {}
};

void sub_00000001402B6B40(void* pThis, Context_1402AD100* pContext);   // 0x00000001402B6B40

// 0x00000001402AD100
void sub_00000001402AD100(void* pThis, Owner_1402AD100* pOwner, int nStart, int nTarget)
{
    Search_1402AD100* pSearch = pOwner->pSearch;
    Context_1402AD100 tContext;
    tContext.pOwner = pOwner;
    tContext.pThird = pSearch->aThird;
    tContext.pFirst = pSearch->aFirst;
    tContext.pSecond = pSearch->aSecond;
    tContext.nTarget = nTarget;
    tContext.nBest = -1;
    tContext.nStart = nStart;
    tContext.pfnIsBlocked = sub_00000001402ABBC0;
    tContext.pfnIsOpen = sub_00000001402ABBF0;
    tContext.pfnVisit = sub_00000001402ABAE0;
    tContext.pfnMark = sub_00000001402ABB50;
    tContext.pfnFinish = sub_00000001402ABD90;
    sub_00000001402B6B40(pThis, &tContext);
}
