struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Object_00000001414DF290
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsReady();
};

struct Locked_00000001414DF290 : Object_00000001414DF290
{
    char unk0x08[0x660 - 0x08];
    _RTL_SRWLOCK tLock;             // 0x660
};

bool sub_00000001414F3D70(Locked_00000001414DF290* pThis, void* pFirst, void* pSecond);   // 0x00000001414F3D70

// When the object is ready, runs 0x1414F3D70 under its exclusive lock and returns its result; otherwise false.
// 0x00000001414DF290
bool sub_00000001414DF290(Locked_00000001414DF290* pThis, void* pFirst, void* pSecond)
{
    if (!pThis->IsReady())
        return false;
    AcquireSRWLockExclusive(&pThis->tLock);
    bool bResult = sub_00000001414F3D70(pThis, pFirst, pSecond);
    ReleaseSRWLockExclusive(&pThis->tLock);
    return bResult;
}
