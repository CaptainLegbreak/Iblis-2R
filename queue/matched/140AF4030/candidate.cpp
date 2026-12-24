// Runs the worker's call under a fault guard; a fault is reported to the filter, which decides whether to wait half a
// second and run it again.
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long nMilliseconds);
struct _EXCEPTION_POINTERS;
extern "C" void* __cdecl _exception_info();
#pragma intrinsic(_exception_info)

struct Bucket_140AF4030;
typedef int (*Visitor_140AF4030)(void*, void*);

// What the merge's callback gets: the bucket, and the visitor with its context.
struct Visit_140AF4030
{
    Bucket_140AF4030* pBucket;              // 0x00
    Visitor_140AF4030 pfnVisit;             // 0x08
    void* pContext;                         // 0x10
};
typedef int (*Merge_140AF4030)(void*, void*, void*, void*, void*, void*, void*, void*);
int sub_0000000140AF53C0(void*, void*, void*, void*, void*, void*, void*, void*);   // 0x0000000140AF53C0
// iblis: differs its result is an error code to the caller
int sub_0000000140AF60B0(Bucket_140AF4030* pBucket, Merge_140AF4030 pfnMerge, Visit_140AF4030* pVisit);   // 0x0000000140AF60B0
void sub_0000000140AF9F00(int nAttempts, void* pTask);   // 0x0000000140AF9F00
// iblis: differs only the attempt count and the task are passed here; the other two arguments are not set
int sub_0000000140AF9F40(_EXCEPTION_POINTERS* pInfo, void* pOwner, int nKind, int nAttempts, void* pTask);   // 0x0000000140AF9F40

struct Bucket_140AF4030
{
    void* pData;                            // 0x00
    void* pTask;                            // 0x08
    char pad10[0x38];
    void* pOwner;                           // 0x48
    int nKind;                              // 0x50

    int sub_0000000140AF4030(Visitor_140AF4030 pfnVisit, void* pContext);   // 0x0000000140AF4030
    int Visit(Visitor_140AF4030 pfnVisit, void* pContext)
    {
        if (!pfnVisit)
            return 10;
        Visit_140AF4030 tVisit = { this, pfnVisit, pContext };
        return sub_0000000140AF60B0(this, sub_0000000140AF53C0, &tVisit);
    }
};

// 0x0000000140AF4030
int Bucket_140AF4030::sub_0000000140AF4030(Visitor_140AF4030 pfnVisit, void* pContext)
{
    int nAttempts = 0;
    int nResult;
    _EXCEPTION_POINTERS* pInfo;
    for (;;)
    {
        __try
        {
            nResult = Visit(pfnVisit, pContext);
            sub_0000000140AF9F00(nAttempts, pTask);
            break;
        }
        __except ((pInfo = (_EXCEPTION_POINTERS*)_exception_info(), sub_0000000140AF9F40(pInfo, pOwner, nKind, ++nAttempts, pTask)))
        {
            Sleep(500);
        }
    }
    return nResult;
}
