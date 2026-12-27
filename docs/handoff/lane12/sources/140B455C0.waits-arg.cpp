// iblis: std:c++17
// Closes the text input session: leaves the edit context, hides the on-screen keyboard, clears the session's settings
// and takes the event handlers off again (C++/WinRT, Windows.UI.Text.Core and Windows.UI.ViewManagement.Core).
struct sub_0000000140B45010_Guid { unsigned int a; unsigned short b, c; unsigned char d[8]; };

struct D2Object140B44940Strc
{
    virtual int QueryInterface(const sub_0000000140B45010_Guid& tId, void** ppOut);
    virtual unsigned int AddRef();
    virtual unsigned int Release();
    virtual int GetIids();
    virtual int GetRuntimeClassName();
    virtual int GetTrustLevel();
};
// 0x0000000140B44940
static __declspec(noinline) void sub_0000000140B44940(D2Object140B44940Strc** ppObject)
{
    D2Object140B44940Strc* pObject = *ppObject;
    *ppObject = nullptr;
    pObject->Release();
}
[[noreturn]] void sub_0000000140B44C30(int nResult);   // 0x0000000140B44C30
// iblis: differs every path of its body ends in a throw

// ICoreInputView3
struct InputView3_140B455C0 : D2Object140B44940Strc
{
    virtual int TryShow(bool* pDone);
    virtual int TryShowWithKind(int nKind, bool* pDone);
    virtual int TryHide(bool* pDone);
};
// winrt::event_token
struct event_token { long long value; explicit operator bool() const noexcept { return value != 0; } };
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
    virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13();
    virtual void Slot14(); virtual void Slot15(); virtual void Slot16(); virtual void Slot17();
    virtual void Slot18(); virtual void Slot19(); virtual void Slot20(); virtual void Slot21();
    virtual void Slot22(); virtual void Slot23(); virtual void Slot24(); virtual void Slot25();
    virtual void Slot26(); virtual void Slot27(); virtual void Slot28();
    virtual int remove_CompositionCompleted(event_token nToken);
    virtual void Slot30(); virtual void Slot31();
    virtual int NotifyFocusEnter();
    virtual int NotifyFocusLeave();
};

extern "C" long long _InterlockedIncrement64(long long volatile*);
extern "C" long long _InterlockedDecrement64(long long volatile*);
extern "C" void* _InterlockedCompareExchangePointer(void* volatile*, void*, void*);
#pragma intrinsic(_InterlockedIncrement64, _InterlockedDecrement64, _InterlockedCompareExchangePointer)
struct Factory_140B451A0 : D2Object140B44940Strc { virtual int Get(void** ppOut); };
struct HeaderHSTRING_140B451A0
{
    char aReserved[24];
};
struct HSTRING__;
struct SLIST_ENTRY; union SLIST_HEADER;

extern "C" int __stdcall WindowsCreateStringReference(const wchar_t* sz, unsigned int nLength, HeaderHSTRING_140B451A0* pHeader, HSTRING__** ppString);   // 0x0000000141517A6F
extern "C" int __stdcall RoGetActivationFactory(HSTRING__* pName, const sub_0000000140B45010_Guid& tId, void** ppFactory);   // 0x0000000141517A57
extern "C" int __stdcall CoIncrementMTAUsage(void** ppCookie);   // 0x0000000141517A51
extern "C" SLIST_ENTRY* __stdcall InterlockedPushEntrySList(SLIST_HEADER* pList, SLIST_ENTRY* pEntry);   // 0x0000000141516FE4

[[noreturn]] void sub_0000000140B44930();   // 0x0000000140B44930
// iblis: differs its body only calls the [[noreturn]] abort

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

inline D2Object140B44940Strc* GetFactory(const NameRef_140B451A0& tName)
{
    void* pObject = nullptr;
    int nResult = RoGetActivationFactory(tName.pString, g_000000014169BC20, &pObject);
    if (nResult == (int)0x800401F0)
    {
        void* pCookie;
        CoIncrementMTAUsage(&pCookie);
        nResult = RoGetActivationFactory(tName.pString, g_000000014169BC20, &pObject);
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

// CoreInputView::GetForCurrentView() on the cached factory; copied in from its own unit so that the compiler knows the
// result's slot isn't kept.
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

    D2Object140B44940Strc* pObject = GetFactory(NameRef_140B451A0(g_000000014169BA20, 44));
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

struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    String_14007A040() : pData(aBuffer), nCapacity(15), bLocal(1) { nSize = 0; aBuffer[0] = 0; }
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
struct Callable_14007BF60
{
    unsigned long long nValue;              // 0x00
    void* aStorage[4];                      // 0x08

    Callable_14007BF60() : nValue(1) {}
    Callable_14007BF60& operator=(Callable_14007BF60&& source);   // 0x000000014007BF60
};
struct Object_140615610;
void sub_0000000140615610(Object_140615610* pObject);   // 0x0000000140615610
struct Object_140615610
{
    long long n00 = -1;                    // 0x00
    int n08 = 0;                           // 0x08
    String_14007A040 t10;                   // 0x10
    String_14007A040 t38;                   // 0x38
    String_14007A040 t60;                   // 0x60
    int n88 = 0;                            // 0x88
    int n8C = 0;                            // 0x8C
    Callable_14007BF60 t90;                 // 0x90
    Callable_14007BF60 tB8;                 // 0xB8
    Callable_14007BF60 tE0;                 // 0xE0

    Object_140615610() {}
    ~Object_140615610() { sub_0000000140615610(this); }
    __forceinline Object_140615610& operator=(Object_140615610&& tOther)
    {
        n00 = tOther.n00;
        n08 = tOther.n08;
        t10.MoveFrom(tOther.t10);
        t38.MoveFrom(tOther.t38);
        t60.MoveFrom(tOther.t60);
        n88 = tOther.n88;
        n8C = tOther.n8C;
        t90 = static_cast<Callable_14007BF60&&>(tOther.t90);
        tB8 = static_cast<Callable_14007BF60&&>(tOther.tB8);
        tE0 = static_cast<Callable_14007BF60&&>(tOther.tE0);
        return *this;
    }
};

extern bool g_0000000141C2D730;   // 0x0000000141C2D730
extern Object_140615610 g_0000000141C2D738;   // 0x0000000141C2D738
extern void* g_0000000141C2D840;   // 0x0000000141C2D840
extern event_token g_0000000141C2D848;   // 0x0000000141C2D848
extern event_token g_0000000141C2D850;   // 0x0000000141C2D850
extern event_token g_0000000141C2D858;   // 0x0000000141C2D858
extern const sub_0000000140B45010_Guid g_000000014169BBC0;   // 0x000000014169BBC0
extern const sub_0000000140B45010_Guid g_000000014169BBD8;   // 0x000000014169BBD8

// CoreInputView::GetForCurrentView()
struct View_140B455C0
{
    D2Object140B44940Strc* pObject;

    View_140B455C0() { g_0000000141FA3FB0.Call((void**)&pObject); }
    ~View_140B455C0() { if (pObject) sub_0000000140B44940(&pObject); }
    bool TryHide() const
    {
        bool bDone;
        const ComPtr_140B451A0 tView = TryAs(pObject, g_000000014169BBC0);
        Check(static_cast<InputView3_140B455C0*>(tView.pObject)->TryHide(&bDone));
        return bDone;
    }
    void remove_PrimaryViewShowing(const event_token& nToken) const
    {
        const ComPtr_140B451A0 tView = TryAs(pObject, g_000000014169BBD8);
        static_cast<InputView4_140B455C0*>(tView.pObject)->remove_PrimaryViewShowing(nToken);
    }
};

// 0x0000000140B455C0
void sub_0000000140B455C0()
{
    if (g_0000000141C2D730)
    {
        Check(static_cast<EditContext_140B455C0*>(g_0000000141C2D840)->NotifyFocusLeave());
        View_140B455C0().TryHide();
        g_0000000141C2D730 = false;
        g_0000000141C2D738 = Object_140615610();
        if (g_0000000141C2D848)
        {
            View_140B455C0().remove_PrimaryViewShowing(g_0000000141C2D848);
            g_0000000141C2D848 = {};
        }
        if (g_0000000141C2D850)
        {
            View_140B455C0().remove_PrimaryViewShowing(g_0000000141C2D850);
            g_0000000141C2D850 = {};
        }
        if (g_0000000141C2D858)
        {
            static_cast<EditContext_140B455C0*>(g_0000000141C2D840)->remove_CompositionCompleted(g_0000000141C2D858);
            g_0000000141C2D858 = {};
        }
    }
}
