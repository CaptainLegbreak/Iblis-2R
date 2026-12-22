extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct IAllocator_14136C2C0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Reset(void* pMemory);
    virtual void* Intern(const char* szText, int nLength);
};
IAllocator_14136C2C0** sub_0000000141536450();   // 0x0000000141536450

struct Value_14136C2C0
{
    void* p;                    // 0x00
    unsigned nType : 8;         // 0x08
    unsigned bOwned : 1;
    unsigned nSpare : 23;
    void* pExtra;               // 0x10
};
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_00000001415369E0(Value_14136C2C0* pValue) noexcept;   // 0x00000001415369E0
Value_14136C2C0* sub_00000001415375E0(void* pObject, Value_14136C2C0* pResult, void* pArg, Value_14136C2C0* pDefault);   // 0x00000001415375E0

struct Listener_14136C2C0
{
    virtual void Slot0();
    virtual void Fail(void* pContext, unsigned long long nError, const char* szMessage);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Region(void* pContext, void* pRegion);
};
struct Target_14136C2C0
{
    char pad00[0x20];
    Listener_14136C2C0 tListener;     // 0x20
    char pad28[0x50 - 0x28];
    bool bBusy;                       // 0x50
};
struct Self_14136C2C0
{
    void* pVtbl;                      // 0x00
    Target_14136C2C0* pTarget;        // 0x08
    void* pContext;                   // 0x10
};

inline void Load_14136C2C0(Self_14136C2C0* pSelf, void* pJson)
{
    Value_14136C2C0 tDefault;
    tDefault.nType = 4;
    tDefault.bOwned = 1;
    tDefault.pExtra = nullptr;
    tDefault.p = (*sub_0000000141536450())->Intern(g_00000001415F6C40, -1);
    Value_14136C2C0 tRegion;
    sub_00000001415375E0(pJson, &tRegion, nullptr, &tDefault);
    sub_00000001415369E0(&tDefault);
    if (tRegion.nType != 4)
        pSelf->pTarget->tListener.Fail(pSelf->pContext, 0xA00000009ull, g_00000001415F6C40);
    else
        pSelf->pTarget->tListener.Region(pSelf->pContext, tRegion.p);
    sub_00000001415369E0(&tRegion);
}

// 0x000000014136C2C0
void sub_000000014136C2C0(Self_14136C2C0* pSelf, unsigned long long* pError, void* pJson)
{
    unsigned long long nError = *pError;
    pSelf->pTarget->bBusy = false;
    if (nError)
        pSelf->pTarget->tListener.Fail(pSelf->pContext, nError, g_00000001415F6C40);
    else
        Load_14136C2C0(pSelf, pJson);
}
