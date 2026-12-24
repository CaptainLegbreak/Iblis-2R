struct Pool_140F53200
{
    int nCount;      // 0x00
    int a04[3];
    int nSize;       // 0x10
    int n14;
};
struct Pools_140F53200
{
    Pool_140F53200* pPools;   // 0x00
    unsigned int nPools;      // 0x08
    char a0C[0x2C];
    int n38;                  // 0x38
};
extern Pools_140F53200* g_0000000141E0E908;   // 0x0000000141E0E908
extern "C" long _InterlockedExchange(long volatile* p, long n);
#pragma intrinsic(_InterlockedExchange)

struct Counter_140F53200
{
    long volatile n;

    __forceinline void Reset() { _InterlockedExchange(&n, 0); }
};
struct Counters_140F53200
{
    Counter_140F53200 a00, a04, a08, a0C, a10, a14, a18, a1C;
    char a20[0x24];
    Counter_140F53200 t44;     // 0x44
    int n48;                   // 0x48
    int nTotal;                // 0x4C
};

// Sets the counters back to zero and takes the totals of the pools as they are now.
// 0x0000000140F53200
void sub_0000000140F53200(Counters_140F53200* pThis)
{
    pThis->a00.Reset();
    pThis->a04.Reset();
    pThis->a08.Reset();
    pThis->a0C.Reset();
    pThis->a10.Reset();
    pThis->a14.Reset();
    pThis->a18.Reset();
    pThis->a1C.Reset();
    pThis->t44.Reset();
    const Pools_140F53200& T = *g_0000000141E0E908;
    pThis->n48 = T.n38;
    int nTotal = 0;
    unsigned int i = T.nPools;
    while (i != 0)
    {
        --i;
        nTotal += T.pPools[i].nSize * T.pPools[i].nCount;
    }
    pThis->nTotal = nTotal;
}
