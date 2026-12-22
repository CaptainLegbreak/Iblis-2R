// iblis: std:c++17
// C++/WinRT's hresult_error: takes the thread's restricted error info for the code, or originates one, and lets a
// language exception carry its propagation context.
struct sub_0000000140BBF320_Guid { unsigned int a; unsigned short b, c; unsigned char d[8]; };
struct HSTRING__;

struct D2Object140BBEC50Strc
{
    virtual int QueryInterface(const sub_0000000140BBF320_Guid& tId, void** ppOut);
    virtual unsigned int AddRef();
    virtual unsigned int Release();
    virtual int GetErrorDetails(void** ppA, int* pB, void** ppC, void** ppD);
    virtual int GetReference(void** ppReference);
    virtual int CapturePropagationContext(void* pError);
};
extern "C" int __stdcall GetRestrictedErrorInfo(D2Object140BBEC50Strc** ppInfo);   // 0x00000001415A6141
extern "C" int __stdcall RoOriginateLanguageException(int nError, HSTRING__* pMessage, void* pException);   // 0x00000001415A613B

[[noreturn]] void sub_0000000140BBEC40();   // 0x0000000140BBEC40
// iblis: differs its body only calls the [[noreturn]] abort
void sub_0000000140BBEC50(D2Object140BBEC50Strc** ppObject);   // 0x0000000140BBEC50

extern const sub_0000000140BBF320_Guid g_0000000141788DB0;   // 0x0000000141788DB0

struct HResult_140BBECB0
{
    int nValue;
};

struct ComPtr_140BBECB0
{
    D2Object140BBEC50Strc* pObject = nullptr;

    ComPtr_140BBECB0() {}
    ComPtr_140BBECB0(void* p) : pObject((D2Object140BBEC50Strc*)p) {}
    ComPtr_140BBECB0(ComPtr_140BBECB0&& t) : pObject(t.pObject) { t.pObject = nullptr; }
    explicit operator bool() const { return pObject != nullptr; }
    D2Object140BBEC50Strc* operator->() const { return pObject; }
};

inline D2Object140BBEC50Strc* TryAs(D2Object140BBEC50Strc* pObject, const sub_0000000140BBF320_Guid& tId)
{
    if (!pObject)
        return nullptr;
    void* pResult = nullptr;
    pObject->QueryInterface(tId, &pResult);
    return (D2Object140BBEC50Strc*)pResult;
}

struct Raw_140BBECB0 { void* p; };
struct Left_140BBECB0 { D2Object140BBEC50Strc* p; };
struct Error_140BBECB0
{
    struct Handle { void* p; Handle() : p(nullptr) {} } tReference;             // 0x00
    unsigned int nMagic = 0xAABBCCDD;       // 0x08
    HResult_140BBECB0 tCode;                              // 0x0C
    ComPtr_140BBECB0 tInfo;                 // 0x10

    Error_140BBECB0(HResult_140BBECB0 tError);
};

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// 0x0000000140BBECB0
Error_140BBECB0::Error_140BBECB0(HResult_140BBECB0 tError) : tCode(tError)
{
    GetRestrictedErrorInfo(&tInfo.pObject);
    if (!tInfo)
    {
        RoOriginateLanguageException(tError.nValue, nullptr, nullptr);
        GetRestrictedErrorInfo(&tInfo.pObject);
    }
    else
    {
        tInfo->GetReference(&tReference.p);
        if (D2Object140BBEC50Strc* pInfo = tInfo.pObject)
        {
            union { void* pResult; D2Object140BBEC50Strc* pOther; };
            pResult = nullptr;
            pInfo->QueryInterface(g_0000000141788DB0, &pResult);
            D2Object140BBEC50Strc* pLeft = (D2Object140BBEC50Strc*)pResult;
            _ReadWriteBarrier();
            pOther = pLeft;
            if (pLeft)
            {
                pLeft->CapturePropagationContext(nullptr);
                sub_0000000140BBEC50(&pOther);
            }
        }
    }
}
