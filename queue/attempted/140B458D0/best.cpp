// iblis: std:c++17
// Opens the text input session: makes the edit context, listens for the on-screen keyboard and for finished
// compositions, shows the keyboard and keeps the session's settings (C++/WinRT, Windows.UI.Text.Core and
// Windows.UI.ViewManagement.Core).
struct sub_0000000140B45010_Guid { unsigned int a; unsigned short b, c; unsigned char d[8]; };

struct HeaderHSTRING_140B451A0
{
    char aReserved[24];
};
struct HSTRING__;
struct D2Object140B44940Strc
{
    virtual int QueryInterface(const sub_0000000140B45010_Guid& tId, void** ppOut);
    virtual unsigned int AddRef();
    virtual unsigned int Release();
    virtual int GetIids();
    virtual int GetRuntimeClassName();
    virtual int GetTrustLevel();
};
struct Factory_140B451A0 : D2Object140B44940Strc { virtual int Get(void** ppOut); };

extern "C" long long _InterlockedIncrement64(long long volatile*);
extern "C" long long _InterlockedDecrement64(long long volatile*);
extern "C" void* _InterlockedCompareExchangePointer(void* volatile*, void*, void*);
#pragma intrinsic(_InterlockedIncrement64, _InterlockedDecrement64, _InterlockedCompareExchangePointer)
struct SLIST_ENTRY; union SLIST_HEADER;
extern "C" int __stdcall WindowsCreateStringReference(const wchar_t* sz, unsigned int nLength, HeaderHSTRING_140B451A0* pHeader, HSTRING__** ppString);   // 0x0000000141517A6F
extern "C" int __stdcall RoGetActivationFactory(HSTRING__* pName, const sub_0000000140B45010_Guid& tId, void** ppFactory);   // 0x0000000141517A57
extern "C" int __stdcall CoIncrementMTAUsage(void** ppCookie);   // 0x0000000141517A51
extern "C" SLIST_ENTRY* __stdcall InterlockedPushEntrySList(SLIST_HEADER* pList, SLIST_ENTRY* pEntry);   // 0x0000000141516FE4

[[noreturn]] void sub_0000000140B44930();   // 0x0000000140B44930
// iblis: differs its body only calls the [[noreturn]] abort
[[noreturn]] void sub_0000000140B44C30(int nResult);   // 0x0000000140B44C30
// iblis: differs every path of its body ends in a throw
// 0x0000000140B44940
static __declspec(noinline) void sub_0000000140B44940(D2Object140B44940Strc** ppObject)
{
    D2Object140B44940Strc* pObject = *ppObject;
    *ppObject = nullptr;
    pObject->Release();
}

extern const sub_0000000140B45010_Guid g_000000014169BC20;   // 0x000000014169BC20
extern const sub_0000000140B45010_Guid g_000000014169BC78;   // 0x000000014169BC78
extern const wchar_t g_000000014169BA20[];   // 0x000000014169BA20

struct ComPtr_140B451A0
{
    D2Object140B44940Strc* pObject;

    ComPtr_140B451A0(void* p) : pObject((D2Object140B44940Strc*)p) {}
    ComPtr_140B451A0(ComPtr_140B451A0&& t) : pObject(t.pObject) { t.pObject = nullptr; }
    ~ComPtr_140B451A0() { if (pObject) sub_0000000140B44940(&pObject); }
    explicit operator bool() const { return pObject != nullptr; }
    bool IsNull() const { bool b = pObject == nullptr; return b; }

};

inline ComPtr_140B451A0 TryAs(D2Object140B44940Strc* pObject, const sub_0000000140B45010_Guid& tId)
{
    if (!pObject)
        return nullptr;
    void* pResult = nullptr;
    pObject->QueryInterface(tId, &pResult);
    return pResult;
}

inline void Check(int nResult) { if (nResult < 0) sub_0000000140B44C30(nResult); }

struct NameRef_140B451A0
{
    HSTRING__* pString;
    HeaderHSTRING_140B451A0 tHeader;

    NameRef_140B451A0(const wchar_t* sz, unsigned int nLength)
    {
        if (WindowsCreateStringReference(sz, nLength, &tHeader, &pString) != 0)
            sub_0000000140B44930();
    }
};

inline D2Object140B44940Strc* GetFactory(const NameRef_140B451A0& tName, const sub_0000000140B45010_Guid& tId)
{
    void* pObject = nullptr;
    int nResult = RoGetActivationFactory(tName.pString, tId, &pObject);
    if (nResult == (int)0x800401F0)
    {
        void* pCookie;
        CoIncrementMTAUsage(&pCookie);
        nResult = RoGetActivationFactory(tName.pString, tId, &pObject);
    }
    Check(nResult);
    return (D2Object140B44940Strc*)pObject;
}

struct CountGuard_140B451A0
{
    long long volatile& nCount;
    explicit CountGuard_140B451A0(long long volatile& n) : nCount(n) { _InterlockedIncrement64(&nCount); }
    ~CountGuard_140B451A0() { _InterlockedDecrement64(&nCount); }
};

struct FactoryCache_140B451A0
{
    D2Object140B44940Strc* pObject;   // 0x00
    long long volatile nCount;                 // 0x08

    void** Call(void** ppResult);
};
extern FactoryCache_140B451A0 g_0000000141FA3FB0;   // 0x0000000141FA3FB0
extern SLIST_ENTRY g_0000000141FA3FC0;   // 0x0000000141FA3FC0
extern SLIST_HEADER g_0000000141FA3FD0;   // 0x0000000141FA3FD0

inline void* Invoke(D2Object140B44940Strc* const& pFactory)
{
    void* pResult = nullptr;
    Check(static_cast<Factory_140B451A0*>(pFactory)->Get(&pResult));
    return pResult;
}

// The verified body, copied in from its own unit so that the compiler knows the result's slot isn't kept.
// 0x0000000140B451A0
__declspec(noinline) void** FactoryCache_140B451A0::Call(void** ppResult)
{
    {
        CountGuard_140B451A0 tGuard(g_0000000141FA3FB0.nCount);
        if (g_0000000141FA3FB0.pObject)
        {
            *ppResult = Invoke(g_0000000141FA3FB0.pObject);
            return ppResult;
        }
    }

    D2Object140B44940Strc* pObject = GetFactory(NameRef_140B451A0(g_000000014169BA20, 44), g_000000014169BC20);
    bool bPlain = false; { ComPtr_140B451A0 t = TryAs(pObject, g_000000014169BC78); bPlain = !t.pObject; }
    if (bPlain)
    {
        *ppResult = Invoke(pObject);
        sub_0000000140B44940(&pObject);
        return ppResult;
    }

    D2Object140B44940Strc* pLeft = pObject;
    {
        CountGuard_140B451A0 tGuard(g_0000000141FA3FB0.nCount);
        if (_InterlockedCompareExchangePointer((void* volatile*)&g_0000000141FA3FB0.pObject, pLeft, nullptr) == nullptr)
        {
            pObject = nullptr;
            InterlockedPushEntrySList(&g_0000000141FA3FD0, &g_0000000141FA3FC0);
            pLeft = nullptr;
        }
        *ppResult = Invoke(g_0000000141FA3FB0.pObject);
    }
    if (pLeft)
        sub_0000000140B44940(&pObject);
    return ppResult;
}

extern const sub_0000000140B45010_Guid g_000000014169BBE8;   // 0x000000014169BBE8
extern const wchar_t g_000000014169BA80[];   // 0x000000014169BA80

struct FactoryCache_140B453B0
{
    D2Object140B44940Strc* pObject;   // 0x00
    long long volatile nCount;                 // 0x08

    void** Call(void** ppResult);
};
extern FactoryCache_140B453B0 g_0000000141FA3F90;   // 0x0000000141FA3F90
extern SLIST_ENTRY g_0000000141FA3FA0;   // 0x0000000141FA3FA0

// The verified body, copied in from its own unit so that the compiler knows the result's slot isn't kept.
// 0x0000000140B453B0
__declspec(noinline) void** FactoryCache_140B453B0::Call(void** ppResult)
{
    {
        CountGuard_140B451A0 tGuard(g_0000000141FA3F90.nCount);
        if (g_0000000141FA3F90.pObject)
        {
            *ppResult = Invoke(g_0000000141FA3F90.pObject);
            return ppResult;
        }
    }

    D2Object140B44940Strc* pObject = GetFactory(NameRef_140B451A0(g_000000014169BA80, 44), g_000000014169BBE8);
    bool bPlain = false; { ComPtr_140B451A0 t = TryAs(pObject, g_000000014169BC78); bPlain = !t.pObject; }
    if (bPlain)
    {
        *ppResult = Invoke(pObject);
        sub_0000000140B44940(&pObject);
        return ppResult;
    }

    D2Object140B44940Strc* pLeft = pObject;
    {
        CountGuard_140B451A0 tGuard(g_0000000141FA3F90.nCount);
        if (_InterlockedCompareExchangePointer((void* volatile*)&g_0000000141FA3F90.pObject, pLeft, nullptr) == nullptr)
        {
            pObject = nullptr;
            InterlockedPushEntrySList(&g_0000000141FA3FD0, &g_0000000141FA3FA0);
            pLeft = nullptr;
        }
        *ppResult = Invoke(g_0000000141FA3F90.pObject);
    }
    if (pLeft)
        sub_0000000140B44940(&pObject);
    return ppResult;
}

// winrt::event_token
struct event_token { long long value; explicit operator bool() const noexcept { return value != 0; } };
// ICoreInputView3
struct InputView3_140B455C0 : D2Object140B44940Strc
{
    virtual int TryShow(bool* pDone);
    virtual int TryShowWithKind(int nKind, bool* pDone);
    virtual int TryHide(bool* pDone);
};
// ICoreInputView4
struct InputView4_140B455C0 : D2Object140B44940Strc
{
    virtual int add_PrimaryViewShowing(void* pHandler, event_token* pToken);
    virtual int remove_PrimaryViewShowing(event_token nToken);
    virtual int add_PrimaryViewHiding(void* pHandler, event_token* pToken);
    virtual int remove_PrimaryViewHiding(event_token nToken);
};
// ICoreTextEditContext
struct EditContext_140B455C0 : D2Object140B44940Strc
{
    virtual void Slot06(); virtual void Slot07(); virtual void Slot08(); virtual void Slot09();
    virtual void Slot10(); virtual void Slot11(); virtual void Slot12();
    virtual int put_InputPaneDisplayPolicy(int nPolicy);
    virtual void Slot14(); virtual void Slot15(); virtual void Slot16(); virtual void Slot17();
    virtual void Slot18(); virtual void Slot19(); virtual void Slot20(); virtual void Slot21();
    virtual void Slot22(); virtual void Slot23(); virtual void Slot24(); virtual void Slot25();
    virtual void Slot26(); virtual void Slot27();
    virtual int add_CompositionCompleted(void* pHandler, event_token* pToken);
    virtual int remove_CompositionCompleted(event_token nToken);
    virtual void Slot30(); virtual void Slot31();
    virtual int NotifyFocusEnter();
    virtual int NotifyFocusLeave();
};
// ICoreTextServicesManager
struct ServicesManager_140B458D0 : D2Object140B44940Strc
{
    virtual void Slot06(); virtual void Slot07(); virtual void Slot08();
    virtual int CreateEditContext(void** ppContext);
};

struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
// The default allocator, which is installed on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = (IAllocator*)&g_DefaultAllocator;
    }
    return g_pAllocator;
}
inline void* operator new(unsigned long long nSize, int nAlignment) noexcept { return GetAllocator()->Alloc(nSize, nAlignment); }

struct Object_140615610;
struct Record_140B45C90;
Record_140B45C90* sub_0000000140B45C90(Record_140B45C90* pTo, const Record_140B45C90* pFrom);   // 0x0000000140B45C90
extern bool g_0000000141C2D730;   // 0x0000000141C2D730
extern Object_140615610 g_0000000141C2D738;   // 0x0000000141C2D738
extern void* g_0000000141C2D840;   // 0x0000000141C2D840
extern event_token g_0000000141C2D848;   // 0x0000000141C2D848
extern event_token g_0000000141C2D850;   // 0x0000000141C2D850
extern event_token g_0000000141C2D858;   // 0x0000000141C2D858
extern const sub_0000000140B45010_Guid g_000000014169BBC0;   // 0x000000014169BBC0
extern const sub_0000000140B45010_Guid g_000000014169BBD8;   // 0x000000014169BBD8
extern void* const g_000000014169BB28[];   // 0x000000014169BB28
extern void* const g_000000014169BAE0[];   // 0x000000014169BAE0
extern void* const g_000000014169BB08[];   // 0x000000014169BB08

// A handler object: its table and its reference count; what it calls holds no state.
struct Delegate_140B458D0
{
    const void* pVtbl;
    unsigned int nReferences;

    Delegate_140B458D0(const void* p) : nReferences(1) { pVtbl = p; }
};
struct Handler_140B458D0
{
    D2Object140B44940Strc* pObject;

    explicit Handler_140B458D0(const void* pVtbl) : pObject((D2Object140B44940Strc*)new (0x10) Delegate_140B458D0(pVtbl)) {}
    ~Handler_140B458D0() { if (pObject) sub_0000000140B44940(&pObject); }
};

// CoreInputView::GetForCurrentView()
struct View_140B455C0
{
    D2Object140B44940Strc* pObject;

    View_140B455C0() { g_0000000141FA3FB0.Call((void**)&pObject); }
    ~View_140B455C0() { if (pObject) sub_0000000140B44940(&pObject); }
    bool TryShow(int nKind) const
    {
        bool bDone;
        {
            const ComPtr_140B451A0 tView = TryAs(pObject, g_000000014169BBC0);
            Check(static_cast<InputView3_140B455C0*>(tView.pObject)->TryShowWithKind(nKind, &bDone));
        }
        return bDone;
    }
    event_token PrimaryViewShowing(const Handler_140B458D0& tHandler) const
    {
        event_token tToken{};
        const ComPtr_140B451A0 tView = TryAs(pObject, g_000000014169BBD8);
        Check(static_cast<InputView4_140B455C0*>(tView.pObject)->add_PrimaryViewShowing(tHandler.pObject, &tToken));
        return tToken;
    }
    event_token PrimaryViewHiding(const Handler_140B458D0& tHandler) const
    {
        event_token tToken{};
        const ComPtr_140B451A0 tView = TryAs(pObject, g_000000014169BBD8);
        Check(static_cast<InputView4_140B455C0*>(tView.pObject)->add_PrimaryViewHiding(tHandler.pObject, &tToken));
        return tToken;
    }
};
// CoreTextServicesManager::GetForCurrentView()
struct Manager_140B458D0
{
    D2Object140B44940Strc* pObject;

    Manager_140B458D0() { g_0000000141FA3F90.Call((void**)&pObject); }
    ~Manager_140B458D0() { if (pObject) sub_0000000140B44940(&pObject); }
    ComPtr_140B451A0 CreateEditContext() const
    {
        void* pContext = nullptr;
        Check(static_cast<ServicesManager_140B458D0*>(pObject)->CreateEditContext(&pContext));
        return pContext;
    }
};
struct Context_140B458D0
{
    static void Set(ComPtr_140B451A0&& tOther)
    {
        if (g_0000000141C2D840)
            sub_0000000140B44940((D2Object140B44940Strc**)&g_0000000141C2D840);
        g_0000000141C2D840 = tOther.pObject;
        tOther.pObject = nullptr;
    }
};
inline EditContext_140B455C0* Context() { return static_cast<EditContext_140B455C0*>(g_0000000141C2D840); }
inline event_token AddCompleted(const Handler_140B458D0& tHandler)
{
    event_token tToken{};
    Check(Context()->add_CompositionCompleted(tHandler.pObject, &tToken));
    return tToken;
}

// 0x0000000140B458D0
void sub_0000000140B458D0(const Object_140615610* pSettings)
{
    if (!g_0000000141C2D730)
    {
        Context_140B458D0::Set(Manager_140B458D0().CreateEditContext());
        Check(Context()->put_InputPaneDisplayPolicy(1));
        Check(Context()->NotifyFocusEnter());
        {
            const Handler_140B458D0 tHandler(g_000000014169BB28);
            g_0000000141C2D848 = View_140B455C0().PrimaryViewShowing(tHandler);
        }
        {
            const Handler_140B458D0 tHandler(g_000000014169BAE0);
            event_token tToken{};
            {
                const View_140B455C0 tCurrent;
                const ComPtr_140B451A0 tView = TryAs(tCurrent.pObject, g_000000014169BBD8);
                Check(static_cast<InputView4_140B455C0*>(tView.pObject)->add_PrimaryViewHiding(tHandler.pObject, &tToken));
            }
            g_0000000141C2D850 = tToken;
        }
        {
            const Handler_140B458D0 tHandler(g_000000014169BB08);
            g_0000000141C2D858 = AddCompleted(tHandler);
        }
        if (View_140B455C0().TryShow(7))
        {
            g_0000000141C2D730 = true;
            sub_0000000140B45C90((Record_140B45C90*)&g_0000000141C2D738, (const Record_140B45C90*)pSettings);
        }
    }
}
