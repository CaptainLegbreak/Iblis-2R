struct _RTL_CRITICAL_SECTION_1 { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void* pCriticalSection);
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
extern const char g_000000014166B600[];   // 0x000000014166B600

struct ListHead_1407AC5D0
{
    ListHead_1407AC5D0* pNext;
    ListHead_1407AC5D0* pPrev;

    void Init()
    {
        pPrev = this;
        pNext = this;
    }
};
struct Vector_1407AC5D0
{
    void* pBegin;
    void* pEnd;
    void* pCapacity;
};
struct Connection_1407AC370
{
    const void* pVtbl;                           // 0x00
    int n08;                                // 0x08
    char unk0x0C[0x0C];
    long long n18;                          // 0x18
    char unk0x20[0x18];
    Vector_1407AC5D0 tVector38;             // 0x38
    char unk0x50[0x10];
    Vector_1407AC5D0 tVector60;             // 0x60
    char unk0x78[0x48];
    _RTL_CRITICAL_SECTION_1 tLock;          // 0xC0
    char unk0xE8[0x18];
    ListHead_1407AC5D0 tList;               // 0x100
    char aMember110[0x138];                 // 0x110
    _RTL_CRITICAL_SECTION_1 tLock2;         // 0x248
    char unk0x270[0x40];
    void* p2B0;                             // 0x2B0
    void* p2B8;                             // 0x2B8
    void* p2C0;                             // 0x2C0
};
void Queue_1407ABE00(void* pMember);   // 0x00000001407ABE00
// iblis: differs the queue's constructor, called here on raw member storage; same register and no result
void sub_00000001407AC910(Connection_1407AC370* pThis, int nParam, void* pParam1, void* pParam2, int nDropped);   // 0x00000001407AC910

// Constructor: clears the members, sets up both locks, the empty list and the member at 0x110, initialises from
// the parameters, then marks 0x18 unset.
// The fifth parameter is never read: both callers (0x1407AC4D0, 0x1407AC550) keep a stack slot for it and set nothing.
// 0x00000001407AC5D0
Connection_1407AC370* sub_00000001407AC5D0(Connection_1407AC370* pThis, int nParam, void* pParam1, void* pParam2, void* pUnused)
{
    pThis->pVtbl = g_000000014166B600;
    pThis->n08 = 0;
    memset(&pThis->tVector38, 0, sizeof(pThis->tVector38));
    memset(&pThis->tVector60, 0, sizeof(pThis->tVector60));
    InitializeCriticalSection(&pThis->tLock);
    pThis->tList.Init();
    Queue_1407ABE00(pThis->aMember110);
    InitializeCriticalSection(&pThis->tLock2);
    pThis->p2B0 = nullptr;
    pThis->p2C0 = nullptr;
    pThis->p2B8 = nullptr;
    sub_00000001407AC910(pThis, nParam, pParam1, pParam2, 0);
    pThis->n18 = -1;
    return pThis;
}
