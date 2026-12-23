// iblis: std:c++17
// C++/WinRT's cached activation factory: calls the class's first factory method, on the cached factory when there is
// one, else on a new factory that is cached when it is agile.
extern "C" long long _InterlockedIncrement64(long long volatile*);
extern "C" long long _InterlockedDecrement64(long long volatile*);
extern "C" void* _InterlockedCompareExchangePointer(void* volatile*, void*, void*);
#pragma intrinsic(_InterlockedIncrement64, _InterlockedDecrement64, _InterlockedCompareExchangePointer)

struct sub_0000000140BBF320_Guid { unsigned int a; unsigned short b, c; unsigned char d[8]; };

struct HeaderHSTRING_140BBF4B0
{
    char aReserved[24];
};
struct HSTRING__;
struct D2Object140BBEC50Strc
{
    virtual int QueryInterface(const sub_0000000140BBF320_Guid& tId, void** ppOut);
    virtual unsigned int AddRef();
    virtual unsigned int Release();
    virtual int GetIids();
    virtual int GetRuntimeClassName();
    virtual int GetTrustLevel();
    virtual int Get(void** ppOut);
};
struct SLIST_ENTRY; union SLIST_HEADER;

extern "C" int __stdcall WindowsCreateStringReference(const wchar_t* sz, unsigned int nLength, HeaderHSTRING_140BBF4B0* pHeader, HSTRING__** ppString);   // 0x00000001415A612F
extern "C" int __stdcall RoGetActivationFactory(HSTRING__* pName, const sub_0000000140BBF320_Guid& tId, void** ppFactory);   // 0x00000001415A6117
extern "C" int __stdcall CoIncrementMTAUsage(void** ppCookie);   // 0x00000001415A6111
extern "C" SLIST_ENTRY* __stdcall InterlockedPushEntrySList(SLIST_HEADER* pList, SLIST_ENTRY* pEntry);   // 0x00000001415A56A4

[[noreturn]] void sub_0000000140BBEC40();   // 0x0000000140BBEC40
// iblis: differs its body only calls the [[noreturn]] abort
// 0x0000000140BBEC50
static __declspec(noinline) void sub_0000000140BBEC50(D2Object140BBEC50Strc** ppObject)
{
    D2Object140BBEC50Strc* pObject = *ppObject;
    *ppObject = nullptr;
    pObject->Release();
}
[[noreturn]] void sub_0000000140BBEF40(int nResult);   // 0x0000000140BBEF40

extern const sub_0000000140BBF320_Guid g_0000000141788D98;   // 0x0000000141788D98
extern const sub_0000000140BBF320_Guid g_0000000141788E18;   // 0x0000000141788E18
extern const wchar_t g_0000000141788E60[];   // 0x0000000141788E60

struct ComPtr_140BBF4B0
{
    D2Object140BBEC50Strc* pObject;

    ComPtr_140BBF4B0(void* p) : pObject((D2Object140BBEC50Strc*)p) {}
    ComPtr_140BBF4B0(ComPtr_140BBF4B0&& t) : pObject(t.pObject) { t.pObject = nullptr; }
    ~ComPtr_140BBF4B0() { if (pObject) sub_0000000140BBEC50(&pObject); }
    explicit operator bool() const { return pObject != nullptr; }
    bool IsNull() const { bool b = pObject == nullptr; return b; }

};

inline ComPtr_140BBF4B0 TryAs(D2Object140BBEC50Strc* pObject, const sub_0000000140BBF320_Guid& tId)
{
    if (!pObject)
        return nullptr;
    void* pResult = nullptr;
    pObject->QueryInterface(tId, &pResult);
    return pResult;
}

inline void Check(int nResult) { if (nResult < 0) sub_0000000140BBEF40(nResult); }

struct NameRef_140BBF4B0
{
    HSTRING__* pString;
    HeaderHSTRING_140BBF4B0 tHeader;

    NameRef_140BBF4B0(const wchar_t* sz, unsigned int nLength)
    {
        if (WindowsCreateStringReference(sz, nLength, &tHeader, &pString) != 0)
            sub_0000000140BBEC40();
    }
};

inline D2Object140BBEC50Strc* GetFactory(const NameRef_140BBF4B0& tName)
{
    void* pObject = nullptr;
    int nResult = RoGetActivationFactory(tName.pString, g_0000000141788D98, &pObject);
    if (nResult == (int)0x800401F0)
    {
        void* pCookie;
        CoIncrementMTAUsage(&pCookie);
        nResult = RoGetActivationFactory(tName.pString, g_0000000141788D98, &pObject);
    }
    Check(nResult);
    return (D2Object140BBEC50Strc*)pObject;
}

struct CountGuard_140BBF4B0
{
    long long volatile& nCount;
    explicit CountGuard_140BBF4B0(long long volatile& n) : nCount(n) { _InterlockedIncrement64(&nCount); }
    ~CountGuard_140BBF4B0() { _InterlockedDecrement64(&nCount); }
};

struct FactoryCache_140BBF4B0
{
    D2Object140BBEC50Strc* pObject;   // 0x00
    long long volatile nCount;                 // 0x08

    void** Call(void** ppResult);
};
extern FactoryCache_140BBF4B0 g_00000001420935D0;   // 0x00000001420935D0
extern char g_00000001420935E0[];   // 0x00000001420935E0
extern char g_00000001420935F0[];   // 0x00000001420935F0

inline void* Invoke(D2Object140BBEC50Strc* const& pFactory)
{
    void* pResult = nullptr;
    Check(pFactory->Get(&pResult));
    return pResult;
}

// 0x0000000140BBF4B0
void** FactoryCache_140BBF4B0::Call(void** ppResult)
{
    {
        CountGuard_140BBF4B0 tGuard(g_00000001420935D0.nCount);
        if (g_00000001420935D0.pObject)
        {
            *ppResult = Invoke(g_00000001420935D0.pObject);
            return ppResult;
        }
    }

    D2Object140BBEC50Strc* pObject = GetFactory(NameRef_140BBF4B0(g_0000000141788E60, 44));
    bool bPlain = false; { ComPtr_140BBF4B0 t = TryAs(pObject, g_0000000141788E18); bPlain = !t.pObject; }
    if (bPlain)
    {
        *ppResult = Invoke(pObject);
        sub_0000000140BBEC50(&pObject);
        return ppResult;
    }

    D2Object140BBEC50Strc* pLeft = pObject;
    {
        CountGuard_140BBF4B0 tGuard(g_00000001420935D0.nCount);
        if (_InterlockedCompareExchangePointer((void* volatile*)&g_00000001420935D0.pObject, pLeft, nullptr) == nullptr)
        {
            pObject = nullptr;
            InterlockedPushEntrySList((SLIST_HEADER*)g_00000001420935F0, (SLIST_ENTRY*)g_00000001420935E0);
            pLeft = nullptr;
        }
        *ppResult = Invoke(g_00000001420935D0.pObject);
    }
    if (pLeft)
        sub_0000000140BBEC50(&pObject);
    return ppResult;
}
