// Takes the object's two locks and, when it has a handle, asks the global service about it. False without an object.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct _RTL_SRWLOCK_STUB;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK_STUB* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK_STUB* pLock);

struct RefCount_1405DAED0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};
struct Service_1405DE130
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual bool Query(void** ppHandle);
};
struct Handle_1405DAED0
{
    Service_1405DE130* pObject;             // 0x00
    RefCount_1405DAED0* pControl;           // 0x08

    ~Handle_1405DAED0()
    {
        RefCount_1405DAED0* pRep = pControl;
        if (pRep)
        {
            if (_InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
            {
                pRep->Destroy();
                long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
                if (nWeaks - 1 == 0)
                    pRep->DeleteThis();
            }
        }
    }
};
struct LockedHandle_1405DAED0
{
    Handle_1405DAED0 tHandle;               // 0x00
    _RTL_SRWLOCK_STUB* pLock;               // 0x10
    bool bLocked;                           // 0x18

    ~LockedHandle_1405DAED0()
    {
        if (bLocked)
            ReleaseSRWLockExclusive(pLock);
    }
};
LockedHandle_1405DAED0 sub_00000001405DAED0();   // 0x00000001405DAED0

struct Object_1405DE130
{
    void* pLock;                            // 0x00
    void* pInnerLock;                       // 0x08
    void* pHandle;                          // 0x10
    char aUnknown18[0x64 - 0x18];
    bool bClosing;                          // 0x64
};
struct Guard_1405DE130
{
    void** ppLock;

    explicit Guard_1405DE130(void** pp) : ppLock(pp) { AcquireSRWLockExclusive((_RTL_SRWLOCK_STUB*)ppLock); }
    ~Guard_1405DE130() { ReleaseSRWLockExclusive((_RTL_SRWLOCK_STUB*)ppLock); }
};

// 0x00000001405DE130
bool sub_00000001405DE130(Object_1405DE130** ppObject)
{
    Object_1405DE130* pObject = *ppObject;
    if (!pObject)
        return false;
    Guard_1405DE130 tLock(&pObject->pLock);
    pObject->bClosing = true;
    Guard_1405DE130 tInner(&pObject->pInnerLock);
    if (pObject->pHandle)
        return sub_00000001405DAED0().tHandle.pObject->Query(&pObject->pHandle);
    return true;
}
