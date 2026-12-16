// 0x00000001402F4F10  fills a path-search context with the grid callbacks and runs the search

struct Unk1402F39D0;
struct Owner1402F38F0;
struct Owner_1402F3960;

bool sub_00000001402F39D0(Unk1402F39D0* pThis, int nX, int nY);   // 0x00000001402F39D0
bool sub_00000001402F3A00(Unk1402F39D0* pThis, int nX, int nY);   // 0x00000001402F3A00
void sub_00000001402F38F0(Owner1402F38F0* pOwner, int nX, int nY);   // 0x00000001402F38F0
void sub_00000001402F3960(Owner_1402F3960* pOwner, int nX, int nY);   // 0x00000001402F3960
void sub_00000001402F3BA0(Owner1402F38F0* pOwner, int nX, int nY);   // 0x00000001402F3BA0

struct Search_1402F4F10
{
    char unk0x00[0x08];
    char aFirst[0x50];                      // 0x08
    char aSecond[0x50];                     // 0x58
    char aThird[0x10];                      // 0xA8
};

struct Owner_1402F4F10
{
    char unk0x00[0x18];
    Search_1402F4F10* pSearch;              // 0x18
};

struct Pair_1402F4F10
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Context_1402F4F10
{
    Owner_1402F4F10* pOwner;                // 0x00
    void* pThird;                           // 0x08
    void* pFirst;                           // 0x10
    void* pSecond;                          // 0x18
    int nTarget;                            // 0x20
    int nBest;                              // 0x24
    int nStart;                             // 0x28
    struct { int nValue; } tSteps;          // 0x2C
    bool (*pfnIsBlocked)(Unk1402F39D0*, int, int);      // 0x30
    bool (*pfnIsOpen)(Unk1402F39D0*, int, int);         // 0x38
    Pair_1402F4F10 tReserved;               // 0x40
    void (*pfnVisit)(Owner1402F38F0*, int, int);        // 0x50
    void (*pfnMark)(Owner_1402F3960*, int, int);        // 0x58
    void (*pfnFinish)(Owner1402F38F0*, int, int);       // 0x60

    Context_1402F4F10() : tSteps(), tReserved() {}
};

void sub_00000001402FE970(void* pThis, Context_1402F4F10* pContext);   // 0x00000001402FE970

// 0x00000001402F4F10
void sub_00000001402F4F10(void* pThis, Owner_1402F4F10* pOwner, int nStart, int nTarget)
{
    Search_1402F4F10* pSearch = pOwner->pSearch;
    Context_1402F4F10 tContext;
    tContext.pOwner = pOwner;
    tContext.pThird = pSearch->aThird;
    tContext.pFirst = pSearch->aFirst;
    tContext.pSecond = pSearch->aSecond;
    tContext.nTarget = nTarget;
    tContext.nBest = -1;
    tContext.nStart = nStart;
    tContext.pfnIsBlocked = sub_00000001402F39D0;
    tContext.pfnIsOpen = sub_00000001402F3A00;
    tContext.pfnVisit = sub_00000001402F38F0;
    tContext.pfnMark = sub_00000001402F3960;
    tContext.pfnFinish = sub_00000001402F3BA0;
    sub_00000001402FE970(pThis, &tContext);
}
