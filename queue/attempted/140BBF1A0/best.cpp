// iblis: std:c++17
// C++/WinRT's make_marshaler: a free-threaded marshaler object that keeps the outer object and the COM marshaler.
#include "D2R/Allocator.h"
struct sub_0000000140BBF320_Guid { unsigned int a; unsigned short b, c; unsigned char d[8]; };
struct D2Object140BBEC50Strc
{
    virtual int QueryInterface(const sub_0000000140BBF320_Guid& tId, void** ppOut);
    virtual unsigned int AddRef();
    virtual unsigned int Release();
};
extern "C" int __stdcall CoCreateFreeThreadedMarshaler(D2Object140BBEC50Strc* pOuter, D2Object140BBEC50Strc** ppMarshaler);   // 0x00000001415A610B
void sub_0000000140BBEC50(D2Object140BBEC50Strc** ppObject);   // 0x0000000140BBEC50

extern const sub_0000000140BBF320_Guid g_0000000141788DC0;   // 0x0000000141788DC0
extern void* g_0000000141788D18[];   // 0x0000000141788D18

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct ComPtr_140BBF1A0
{
    D2Object140BBEC50Strc* pObject = nullptr;

    ComPtr_140BBF1A0() {}
    ComPtr_140BBF1A0(decltype(nullptr)) {}
    ComPtr_140BBF1A0(void* p) : pObject((D2Object140BBEC50Strc*)p) {}
    ComPtr_140BBF1A0(ComPtr_140BBF1A0&& t) : pObject(t.pObject) { t.pObject = nullptr; _ReadWriteBarrier(); }
    ~ComPtr_140BBF1A0() { ReleaseRef(); }
    void ReleaseRef() { if (pObject) sub_0000000140BBEC50(&pObject); }
    void AddRef() { if (pObject) pObject->AddRef(); }
    void CopyFrom(D2Object140BBEC50Strc* p)
    {
        if (pObject != p)
        {
            ReleaseRef();
            pObject = p;
            AddRef();
        }
    }
    explicit operator bool() const { return pObject != nullptr; }
    ComPtr_140BBF1A0 TryAs(const sub_0000000140BBF320_Guid& tId) const
    {
        if (!pObject)
            return nullptr;
        void* pResult = nullptr;
        pObject->QueryInterface(tId, &pResult);
        return pResult;
    }
};

struct Marshaler_140BBF1A0
{
    void** pVtbl;                           // 0x00
    ComPtr_140BBF1A0 tObject;               // 0x08
    ComPtr_140BBF1A0 tMarshaler;            // 0x10
    int nRefs;                              // 0x18

    static ComPtr_140BBF1A0 GetMarshaler()
    {
        ComPtr_140BBF1A0 tUnknown;
        CoCreateFreeThreadedMarshaler(nullptr, &tUnknown.pObject);
        return tUnknown ? ComPtr_140BBF1A0(tUnknown.TryAs(g_0000000141788DC0)) : ComPtr_140BBF1A0(nullptr);
    }
    Marshaler_140BBF1A0(D2Object140BBEC50Strc* p) : pVtbl(g_0000000141788D18), tMarshaler(GetMarshaler()), nRefs(1)
    {
        tObject.CopyFrom(p);
    }
};
struct Nothrow_140BBF1A0 {};
inline void* operator new(unsigned long long nSize, const Nothrow_140BBF1A0&) noexcept { return GetAllocator()->Allocate(nSize, 16); }

// 0x0000000140BBF1A0
int sub_0000000140BBF1A0(D2Object140BBEC50Strc* pOuter, void** ppResult)
{
    Nothrow_140BBF1A0 tNothrow;
    *ppResult = new (tNothrow) Marshaler_140BBF1A0(pOuter);
    return *ppResult ? 0 : (int)0x8007000E;
}
