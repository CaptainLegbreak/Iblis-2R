// iblis: std:c++17
#include <atomic>

extern "C" short _InterlockedExchangeAdd16(short volatile* pAddend, short nValue);
#pragma intrinsic(_InterlockedExchangeAdd16)

struct PoolAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct Pools
{
    char pad000[0x1A8];
    PoolAllocator tAllocator;               // 0x1A8
};
Pools* sub_0000000140750C80();   // 0x0000000140750C80
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct RefCount_1407544D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C

    bool AddUse()
    {
        int nCount = nUses.load(std::memory_order_relaxed);
        while (nCount != 0)
        {
            if (nUses.compare_exchange_strong(nCount, nCount + 1))
                return true;
        }
        return false;
    }
};
struct Shared_1407544D0
{
    void* p;                                // 0x00
    RefCount_1407544D0* pRep;               // 0x08

    __forceinline Shared_1407544D0(const Shared_1407544D0& t) : p(t.p), pRep(t.pRep)
    {
        if (pRep && !pRep->AddUse())
            p = nullptr;
    }
    ~Shared_1407544D0();
};
struct Handler_1407544D0
{
    Shared_1407544D0 tState;                // 0x00
    void* pValue;                           // 0x10

    __forceinline Handler_1407544D0(const Handler_1407544D0& t) : tState(t.tState), pValue(t.pValue) {}
};

struct Job_1407595F0
{
    virtual void Destroy(int nFlags);
    char aUnk0x08[0x20];                    // 0x08
    short nRefs;                            // 0x28

    __forceinline void Free()
    {
        Destroy(0);
        sub_0000000140750C80()->tAllocator.Free(this);
    }
    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd16(&nRefs, -1) == 1)
            Free();
    }
};
struct JobPointer_1407544D0
{
    Job_1407595F0* pShared;                 // 0x00

    JobPointer_1407544D0(const JobPointer_1407544D0&);
    __forceinline ~JobPointer_1407544D0()
    {
        if (pShared && _InterlockedExchangeAdd16(&pShared->nRefs, -1) == 1)
        {
            Job_1407595F0* const pJob = pShared;
            pJob->Destroy(0);
            sub_0000000140750C80()->tAllocator.Free(pJob);
        }
    }
};
// non-original: noalias stands for what the original build knew about these three: none keeps the address of its argument.
__declspec(noalias) JobPointer_1407544D0 sub_00000001407544D0(Handler_1407544D0 tHandler);   // 0x00000001407544D0
__declspec(noalias) JobPointer_1407544D0 sub_00000001407540F0(Handler_1407544D0 tHandler);   // 0x00000001407540F0
// iblis: differs the same handler and job pointer, which each unit names after itself
__declspec(noalias) JobPointer_1407544D0 sub_0000000140753DA0(void* pFile, Handler_1407544D0 tHandler);   // 0x0000000140753DA0
// iblis: differs the same handler and job pointer, which each unit names after itself

struct OptionalHandler_1407595F0
{
    union { Handler_1407544D0 tValue; };    // 0x00
    bool bSet;                              // 0x18

};
enum { RETRY_SAVE = 0, RETRY_LOAD = 1, RETRY_DELETE = 2 };
struct RetryTask_1407595F0
{
    int nKind;                              // 0x00
    void* pFile;                            // 0x08
    OptionalHandler_1407595F0 tHandler;     // 0x10
};

// Starts a save, load or delete job that failed once more, with the handler it had.
// 0x00000001407595F0
void sub_00000001407595F0(const RetryTask_1407595F0* pThis)
{
    if (pThis->tHandler.bSet)
    {
        switch (pThis->nKind)
        {
        case RETRY_SAVE:
            if (pThis->pFile)
                const JobPointer_1407544D0 tJob = sub_0000000140753DA0(pThis->pFile, pThis->tHandler.tValue);
            else
                sub_0000000140B57020("SaveOperation", 4, "<>", 0, "Retry task could not be attempted again, the file is no longer valid");
            break;
        case RETRY_LOAD:
        {
            const JobPointer_1407544D0 tJob = sub_00000001407540F0(pThis->tHandler.tValue);
            break;
        }
        case RETRY_DELETE:
        {
            const JobPointer_1407544D0 tJob = sub_00000001407544D0(pThis->tHandler.tValue);
            break;
        }
        default:
            sub_0000000140B57020("SaveOperation", 4, "<>", 0, "Retry task type is not recognized");
        }
    }
    else
        sub_0000000140B57020("SaveOperation", 4, "<>", 0, "Retry task could not be attempted again, the container is no longer valid");
}
