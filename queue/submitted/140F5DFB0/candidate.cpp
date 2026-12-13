struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

class sub_0000000140F5DFB0_Target
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual bool IsDone();                  // 0x48
};

struct sub_0000000140F5DFB0_Owner
{
    char pad00[0x18];
    sub_0000000140F5DFB0_Target* pTarget;   // 0x18
};

struct sub_0000000140F5DFB0_Object
{
    char pad00[0x10];
    sub_0000000140F5DFB0_Owner* pOwner;     // 0x10
    char pad18[8];
    CRITICAL_SECTION tLock;                 // 0x20
    char pad48[8];
    int nPending;                           // 0x50
};

// True while work is pending, or while the owner's target exists and is not done.
// 0x0000000140F5DFB0
bool sub_0000000140F5DFB0(sub_0000000140F5DFB0_Object* pObject)
{
    EnterCriticalSection(&pObject->tLock);
    if (pObject->nPending)
    {
        LeaveCriticalSection(&pObject->tLock);
        return true;
    }
    LeaveCriticalSection(&pObject->tLock);
    if (!pObject->pOwner || !pObject->pOwner->pTarget || pObject->pOwner->pTarget->IsDone())
        return false;
    return true;
}
