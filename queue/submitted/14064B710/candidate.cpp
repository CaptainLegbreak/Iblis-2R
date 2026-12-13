struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

void* sub_0000000140BBD990(void* pTable, long long nKind, long long nId);   // 0x0000000140BBD990
// iblis: differs this caller forwards both arguments as full 64-bit registers (mov r8, rbx / mov rdx, rsi), so they are declared 64-bit here

struct sub_000000014064B710_Object
{
    char aUnk00[0x20];
    void* pTable;            // 0x20
    _RTL_SRWLOCK tLock;      // 0x28
};

// Looks up an entry in the table while holding the object's lock.
// 0x000000014064B710
void* sub_000000014064B710(sub_000000014064B710_Object* pObject, long long nId, long long nKind)
{
    AcquireSRWLockExclusive(&pObject->tLock);
    void* pResult = sub_0000000140BBD990(pObject->pTable, nKind, nId);
    ReleaseSRWLockExclusive(&pObject->tLock);
    return pResult;
}
