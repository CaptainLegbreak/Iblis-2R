struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

void* sub_0000000140BBDBB0(void* pTable, long long nId, long long nKind);   // 0x0000000140BBDBB0
// iblis: differs this caller passes the table and both keys; the other declaration only uses the first argument

struct sub_000000014064B610_Object
{
    char aUnk00[0x20];
    void* pTable;            // 0x20
    _RTL_SRWLOCK tLock;      // 0x28
};

// Looks up an entry in the table while holding the object's lock.
// 0x000000014064B610
void* sub_000000014064B610(sub_000000014064B610_Object* pObject, long long nId, long long nKind)
{
    AcquireSRWLockExclusive(&pObject->tLock);
    void* pResult = sub_0000000140BBDBB0(pObject->pTable, nId, nKind);
    ReleaseSRWLockExclusive(&pObject->tLock);
    return pResult;
}
