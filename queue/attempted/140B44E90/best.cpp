// iblis: std:c++17
// C++/WinRT's make_marshaler: a free-threaded marshaler object that keeps the outer object and the COM marshaler.
#include "D2R/Allocator.h"
struct sub_0000000140B45010_Guid { unsigned int a; unsigned short b, c; unsigned char d[8]; };
struct D2Object140B44940Strc
{
    virtual int QueryInterface(const sub_0000000140B45010_Guid& tId, void** ppOut);
    virtual unsigned int AddRef();
    virtual unsigned int Release();
};
extern "C" int __stdcall CoCreateFreeThreadedMarshaler(D2Object140B44940Strc* pOuter, D2Object140B44940Strc** ppMarshaler);   // 0x0000000141517A4B
void sub_0000000140B44940(D2Object140B44940Strc** ppObject);   // 0x0000000140B44940

extern const sub_0000000140B45010_Guid g_000000014169BC48;   // 0x000000014169BC48
extern void* g_000000014169BB48[];   // 0x000000014169BB48

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct ComPtr_140B44E90
{
    D2Object140B44940Strc* pObject = nullptr;

    ComPtr_140B44E90() {}
    ComPtr_140B44E90(decltype(nullptr)) {}
    ComPtr_140B44E90(void* p) : pObject((D2Object140B44940Strc*)p) {}
    ComPtr_140B44E90(ComPtr_140B44E90&& t) : pObject(t.pObject) { t.pObject = nullptr; _ReadWriteBarrier(); }
    ~ComPtr_140B44E90() { ReleaseRef(); }
    void ReleaseRef() { if (pObject) sub_0000000140B44940(&pObject); }
    void AddRef() { if (pObject) pObject->AddRef(); }
    void CopyFrom(D2Object140B44940Strc* p)
    {
        if (pObject != p)
        {
            ReleaseRef();
            pObject = p;
            AddRef();
        }
    }
    explicit operator bool() const { return pObject != nullptr; }
    ComPtr_140B44E90 TryAs(const sub_0000000140B45010_Guid& tId) const
    {
        if (!pObject)
            return nullptr;
        void* pResult = nullptr;
        pObject->QueryInterface(tId, &pResult);
        return pResult;
    }
};

struct Marshaler_140B44E90
{
    void** pVtbl;                           // 0x00
    ComPtr_140B44E90 tObject;               // 0x08
    ComPtr_140B44E90 tMarshaler;            // 0x10
    int nRefs;                              // 0x18

    static ComPtr_140B44E90 GetMarshaler()
    {
        ComPtr_140B44E90 tUnknown;
        CoCreateFreeThreadedMarshaler(nullptr, &tUnknown.pObject);
        return tUnknown ? ComPtr_140B44E90(tUnknown.TryAs(g_000000014169BC48)) : ComPtr_140B44E90(nullptr);
    }
    Marshaler_140B44E90(D2Object140B44940Strc* p) : pVtbl(g_000000014169BB48), tMarshaler(GetMarshaler()), nRefs(1)
    {
        tObject.CopyFrom(p);
    }
};
struct Nothrow_140B44E90 {};
inline void* operator new(unsigned long long nSize, const Nothrow_140B44E90&) noexcept { return GetAllocator()->Allocate(nSize, 16); }

// 0x0000000140B44E90
int sub_0000000140B44E90(D2Object140B44940Strc* pOuter, void** ppResult)
{
    Nothrow_140B44E90 tNothrow;
    *ppResult = new (tNothrow) Marshaler_140B44E90(pOuter);
    return *ppResult ? 0 : (int)0x8007000E;
}
