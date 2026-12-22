struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pSection);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pSection);
struct Object_1414DF130 { char unk0x00[0x660]; _RTL_SRWLOCK tLock; };
char sub_00000001414F3950(void* pObject);   // 0x00000001414F3950
// 0x00000001414DF130
bool sub_00000001414DF130(Object_1414DF130* pObject)
{
    AcquireSRWLockExclusive(&pObject->tLock);
    bool bResult = !sub_00000001414F3950(pObject);
    ReleaseSRWLockExclusive(&pObject->tLock);
    return bResult;
}
