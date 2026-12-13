struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

bool sub_000000014150EFA0(char* pThis, void* p2);   // 0x000000014150EFA0
// iblis: differs called here with two arguments and its byte result is used; whole-program optimization dropped the unused arguments

struct Guarded
{
    char aPad0[0x68];
    char aTable[0x28];
    _RTL_SRWLOCK lock;

    bool Find(void* pKey);
};

// 0x0000000141501270
bool Guarded::Find(void* pKey)
{
    AcquireSRWLockExclusive(&lock);
    bool bResult = sub_000000014150EFA0(aTable, pKey);
    ReleaseSRWLockExclusive(&lock);
    return bResult;
}
