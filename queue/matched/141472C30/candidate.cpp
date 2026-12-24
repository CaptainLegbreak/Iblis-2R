struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

bool sub_0000000141480960(char* pThis, void* p2);   // 0x0000000141480960
// iblis: differs called here with two arguments and its byte result is used; whole-program optimization dropped the unused arguments

struct Guarded
{
    char aPad0[0x68];
    char aTable[0x28];
    _RTL_SRWLOCK lock;

    bool Find(void* pKey);
};

// 0x0000000141472C30
bool Guarded::Find(void* pKey)
{
    AcquireSRWLockExclusive(&lock);
    bool bResult = sub_0000000141480960(aTable, pKey);
    ReleaseSRWLockExclusive(&lock);
    return bResult;
}
