// iblis: std:c++17
// C++/WinRT's cached activation factory: calls the class's first factory method, on the cached factory when there is
// one, else on a new factory that is cached when it is agile.
extern "C" long long _InterlockedIncrement64(long long volatile*);
extern "C" long long _InterlockedDecrement64(long long volatile*);
extern "C" void* _InterlockedCompareExchangePointer(void* volatile*, void*, void*);
#pragma intrinsic(_InterlockedIncrement64, _InterlockedDecrement64, _InterlockedCompareExchangePointer)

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
    virtual int Get(void** ppOut);
};
struct SLIST_ENTRY; union SLIST_HEADER;

extern "C" int __stdcall WindowsCreateStringReference(const wchar_t* sz, unsigned int nLength, HeaderHSTRING_140B451A0* pHeader, HSTRING__** ppString);   // 0x0000000141517A6F
extern "C" int __stdcall RoGetActivationFactory(HSTRING__* pName, const sub_0000000140B45010_Guid& tId, void** ppFactory);   // 0x0000000141517A57
extern "C" int __stdcall CoIncrementMTAUsage(void** ppCookie);   // 0x0000000141517A51
extern "C" SLIST_ENTRY* __stdcall InterlockedPushEntrySList(SLIST_HEADER* pList, SLIST_ENTRY* pEntry);   // 0x0000000141516FE4

[[noreturn]] void sub_0000000140B44930();   // 0x0000000140B44930
// iblis: differs its body only calls the [[noreturn]] abort
// 0x0000000140B44940
static __declspec(noinline) void sub_0000000140B44940(D2Object140B44940Strc** ppObject)
{
    D2Object140B44940Strc* pObject = *ppObject;
    *ppObject = nullptr;
    pObject->Release();
}
[[noreturn]] void sub_0000000140B44C30(int nResult);   // 0x0000000140B44C30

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
    Check(pFactory->Get(&pResult));
    return pResult;
}

// 0x0000000140B451A0
void** FactoryCache_140B451A0::Call(void** ppResult)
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
