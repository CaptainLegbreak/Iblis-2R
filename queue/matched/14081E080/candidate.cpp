// Answers one probe under the object's lock. State 0 runs the job that is set, state 1 sends to the stored address
// (IPv4 or IPv6); the result is what the call left in the object, or 2 in any other state.
struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
};
extern "C" __declspec(dllimport) void EnterCriticalSection(_RTL_CRITICAL_SECTION* pLock);
extern "C" __declspec(dllimport) void LeaveCriticalSection(_RTL_CRITICAL_SECTION* pLock);
extern "C" __declspec(dllimport) unsigned short __stdcall htons(unsigned short nPort);

struct Address16_14081E080 { unsigned char a[16]; };
struct SockAddr_14081E080
{
    unsigned short nFamily;                         // 0x00
    unsigned short nPort;                           // 0x02
    unsigned int nAddress4;                         // 0x04
    Address16_14081E080 tAddress6;                  // 0x08
    unsigned int nScope;                            // 0x18
    unsigned int nPad;                              // 0x1C
};
struct Job_14081E080
{
    virtual void* Destroy(unsigned int nFlags) = 0;
    virtual void Run(void* pArg, int nMode) = 0;
    char pad08[0x10];
    int nRefs;                                      // 0x18
};
struct Probe_14081E080
{
    char pad000[0x10];
    int nState;                                     // 0x10
    char pad014[0x14];
    Job_14081E080* pJob;                            // 0x28
    char pad030[0x30];
    union
    {
        unsigned int nAddress4;                     // 0x60
        Address16_14081E080 tAddress6;
    };
    int nKind;                                      // 0x70
    char pad074[4];
    unsigned short nPort;                           // 0x78
    char pad07A[0x248 - 0x7A];
    _RTL_CRITICAL_SECTION tLock;                    // 0x248
    char pad270[0x10];
    int nResult;                                    // 0x280
};
void sub_000000014081E1C0(Probe_14081E080* pThis, void* pArg, const SockAddr_14081E080* pAddress);   // 0x000000014081E1C0
// iblis: differs the third argument is a pointer: this caller passes the address of a filled socket address in r8, the other one only a zero

static __forceinline int VanishingLoop(int n) { int i = 0; while (i < n) ++i; return i; }
struct Lock_14081E080
{
    _RTL_CRITICAL_SECTION* pLock;
    explicit Lock_14081E080(_RTL_CRITICAL_SECTION* p) : pLock(p) { EnterCriticalSection(pLock); }
    ~Lock_14081E080() { LeaveCriticalSection(pLock); }
    long long aPad[2];
};
struct JobRef_14081E080
{
    Job_14081E080* p;
    explicit JobRef_14081E080(Job_14081E080* pJob) : p(pJob) { ++p->nRefs; }
    ~JobRef_14081E080() { if (--p->nRefs <= 0) p->Destroy(1); }
};

// 0x000000014081E080
int sub_000000014081E080(Probe_14081E080* pThis, void* pArg)
{
    Lock_14081E080 tLock(&pThis->tLock);
    int nResult = 2; Job_14081E080* pJob = pThis->pJob; pThis->nResult = 0;
    switch (pThis->nState)
    {
    case 0:
        if (pJob)
        {
            JobRef_14081E080 tRef(pJob);
            pJob->Run(pArg, 1);
        }
        else
            sub_000000014081E1C0(pThis, pArg, nullptr);
        nResult = pThis->nResult;
        break;
    case 1:
    {
        SockAddr_14081E080 tAddress = {};
        if (pThis->nKind != 0)
        {
            switch (pThis->nKind)
            {
            case 1:
                tAddress.nFamily = 2;               // AF_INET
                tAddress.nPort = htons(pThis->nPort);
                tAddress.nAddress4 = pThis->nAddress4;
                break;
            case 2:
                tAddress.nFamily = 0x17;            // AF_INET6
                tAddress.nPort = htons(pThis->nPort);
                tAddress.tAddress6 = pThis->tAddress6;
                break;
            }
        }
        VanishingLoop(1);                           // leaves only the alignment before the call
        sub_000000014081E1C0(pThis, pArg, &tAddress);
        nResult = pThis->nResult;
        break;
    }
    }
    return nResult;
}
