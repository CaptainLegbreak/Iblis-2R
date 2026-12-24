struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

void* sub_0000000140B43680(void* pTable, long long nKind, long long nId);   // 0x0000000140B43680
// iblis: differs this caller forwards both arguments as full 64-bit registers (mov r8, rbx / mov rdx, rsi), so they are declared 64-bit here

struct sub_00000001405DBF60_Object
{
    char aUnk00[0x20];
    void* pTable;            // 0x20
    _RTL_SRWLOCK tLock;      // 0x28
};

// Looks up an entry in the table while holding the object's lock.
// 0x00000001405DBF60
void* sub_00000001405DBF60(sub_00000001405DBF60_Object* pObject, long long nId, long long nKind)
{
    AcquireSRWLockExclusive(&pObject->tLock);
    void* pResult = sub_0000000140B43680(pObject->pTable, nKind, nId);
    ReleaseSRWLockExclusive(&pObject->tLock);
    return pResult;
}
