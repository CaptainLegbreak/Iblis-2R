extern const char g_debug[];   // 0x0000000141568C30

struct IAllocator_1412DDA60
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Reset(void* pMemory);
    virtual void* Intern(const char* szText, int nLength);
};
IAllocator_1412DDA60** sub_00000001414A7E10();   // 0x00000001414A7E10
// iblis: differs the same object under the type this unit uses

struct Value_1412DDA60
{
    void* p;                    // 0x00
    unsigned nType : 8;         // 0x08
    unsigned bOwned : 1;
    unsigned nSpare : 23;
    void* pExtra;               // 0x10
};
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_00000001414A83A0(Value_1412DDA60* pValue) noexcept;   // 0x00000001414A83A0
// iblis: differs the destructor called as a plain function on this unit's own view of the value
Value_1412DDA60* sub_00000001414A8FA0(void* pObject, Value_1412DDA60* pResult, void* pArg, Value_1412DDA60* pDefault);   // 0x00000001414A8FA0
// iblis: differs the same object under the type this unit uses

struct Listener_1412DDA60
{
    virtual void Slot0();
    virtual void Fail(void* pContext, unsigned long long nError, const char* szMessage);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Region(void* pContext, void* pRegion);
};
struct Target_1412DDA60
{
    char pad00[0x20];
    Listener_1412DDA60 tListener;     // 0x20
    char pad28[0x30];
    bool bBusy;                       // 0x50
};
struct Self_1412DDA60
{
    void* pVtbl;                      // 0x00
    Target_1412DDA60* pTarget;        // 0x08
    void* pContext;                   // 0x10
};

inline void Load_1412DDA60(Self_1412DDA60* pSelf, void* pJson)
{
    Value_1412DDA60 tDefault;
    tDefault.nType = 4;
    tDefault.bOwned = 1;
    tDefault.pExtra = nullptr;
    tDefault.p = (*sub_00000001414A7E10())->Intern(g_debug, -1);
    Value_1412DDA60 tRegion;
    sub_00000001414A8FA0(pJson, &tRegion, nullptr, &tDefault);
    sub_00000001414A83A0(&tDefault);
    if (tRegion.nType != 4)
        pSelf->pTarget->tListener.Fail(pSelf->pContext, 0xA00000009ull, "[INTERNAL] Invalid JSON format");
    else
        pSelf->pTarget->tListener.Region(pSelf->pContext, tRegion.p);
    sub_00000001414A83A0(&tRegion);
}

// 0x00000001412DDA60
void sub_00000001412DDA60(Self_1412DDA60* pSelf, unsigned long long* pError, void* pJson)
{
    unsigned long long nError = *pError;
    pSelf->pTarget->bBusy = false;
    if (nError)
        pSelf->pTarget->tListener.Fail(pSelf->pContext, nError, "[INTERNAL] Failed agent request");
    else
        Load_1412DDA60(pSelf, pJson);
}
