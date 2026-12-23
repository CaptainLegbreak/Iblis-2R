struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pSection);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pSection);
struct Object_1414DF130 { char unk0x00[0x660]; _RTL_SRWLOCK tLock; };
struct Owner_1414F3950
{
    bool sub_00000001414F3950();   // 0x00000001414F3950
};
// 0x00000001414DF130
bool sub_00000001414DF130(Object_1414DF130* pObject)
{
    AcquireSRWLockExclusive(&pObject->tLock);
    bool bResult = !((Owner_1414F3950*)pObject)->sub_00000001414F3950();
    ReleaseSRWLockExclusive(&pObject->tLock);
    return bResult;
}
