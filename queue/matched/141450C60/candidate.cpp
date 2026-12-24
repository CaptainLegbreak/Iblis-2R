struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Object_0000000141450C60
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsReady();
};

struct Locked_0000000141450C60 : Object_0000000141450C60
{
    char unk0x08[0x660 - 0x08];
    _RTL_SRWLOCK tLock;             // 0x660
};

bool sub_0000000141465740(Locked_0000000141450C60* pThis, void* pFirst, void* pSecond);   // 0x0000000141465740

// When the object is ready, runs 0x141465740 under its exclusive lock and returns its result; otherwise false.
// 0x0000000141450C60
bool sub_0000000141450C60(Locked_0000000141450C60* pThis, void* pFirst, void* pSecond)
{
    if (!pThis->IsReady())
        return false;
    AcquireSRWLockExclusive(&pThis->tLock);
    bool bResult = sub_0000000141465740(pThis, pFirst, pSecond);
    ReleaseSRWLockExclusive(&pThis->tLock);
    return bResult;
}
