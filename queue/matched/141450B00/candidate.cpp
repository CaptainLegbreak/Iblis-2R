struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pSection);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pSection);
struct Object_141450B00 { char unk0x00[0x660]; _RTL_SRWLOCK tLock; };
struct Owner_141465320
{
    bool sub_0000000141465320();   // 0x0000000141465320
};
// 0x0000000141450B00
bool sub_0000000141450B00(Object_141450B00* pObject)
{
    AcquireSRWLockExclusive(&pObject->tLock);
    bool bResult = !((Owner_141465320*)pObject)->sub_0000000141465320();
    ReleaseSRWLockExclusive(&pObject->tLock);
    return bResult;
}
