// Runs the worker's call under a fault guard; a fault is reported to the filter, which decides whether to wait half a
// second and run it again.
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long nMilliseconds);
struct _EXCEPTION_POINTERS;
extern "C" void* __cdecl _exception_info();
#pragma intrinsic(_exception_info)

struct Bucket_140B6DFA0;
typedef int (*Visitor_140B6DFA0)(void*, void*);

// What the merge's callback gets: the bucket, and the visitor with its context.
struct Visit_140B6DFA0
{
    Bucket_140B6DFA0* pBucket;              // 0x00
    Visitor_140B6DFA0 pfnVisit;             // 0x08
    void* pContext;                         // 0x10
};
typedef int (*Merge_140B6DFA0)(void*, void*, void*, void*, void*, void*, void*, void*);
int sub_0000000140B6F330(void*, void*, void*, void*, void*, void*, void*, void*);   // 0x0000000140B6F330
// iblis: differs its result is an error code to the caller
int sub_0000000140B70020(Bucket_140B6DFA0* pBucket, Merge_140B6DFA0 pfnMerge, Visit_140B6DFA0* pVisit);   // 0x0000000140B70020
void sub_0000000140B73E70(int nAttempts, void* pTask);   // 0x0000000140B73E70
// iblis: differs only the attempt count and the task are passed here; the other two arguments are not set
int sub_0000000140B73EB0(_EXCEPTION_POINTERS* pInfo, void* pOwner, int nKind, int nAttempts, void* pTask);   // 0x0000000140B73EB0

struct Bucket_140B6DFA0
{
    void* pData;                            // 0x00
    void* pTask;                            // 0x08
    char pad10[0x38];
    void* pOwner;                           // 0x48
    int nKind;                              // 0x50

    int sub_0000000140B6DFA0(Visitor_140B6DFA0 pfnVisit, void* pContext);   // 0x0000000140B6DFA0
    int Visit(Visitor_140B6DFA0 pfnVisit, void* pContext)
    {
        if (!pfnVisit)
            return 10;
        Visit_140B6DFA0 tVisit = { this, pfnVisit, pContext };
        return sub_0000000140B70020(this, sub_0000000140B6F330, &tVisit);
    }
};

// 0x0000000140B6DFA0
int Bucket_140B6DFA0::sub_0000000140B6DFA0(Visitor_140B6DFA0 pfnVisit, void* pContext)
{
    int nAttempts = 0;
    int nResult;
    _EXCEPTION_POINTERS* pInfo;
    for (;;)
    {
        __try
        {
            nResult = Visit(pfnVisit, pContext);
            sub_0000000140B73E70(nAttempts, pTask);
            break;
        }
        __except ((pInfo = (_EXCEPTION_POINTERS*)_exception_info(), sub_0000000140B73EB0(pInfo, pOwner, nKind, ++nAttempts, pTask)))
        {
            Sleep(500);
        }
    }
    return nResult;
}
