extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80
extern void* g_00000001417CE390[];   // 0x00000001417CE390
extern char g_00000001417CE248[];   // 0x00000001417CE248

#include <new>
struct FunctionStorage;
extern "C" int __cdecl _purecall();   // 0x000000014156F44C
// iblis: differs the compiler declares _purecall as int(); it is the pure-call slot marker only
// Slot 0 stands for the compiler's deleting destructor.
struct FunctionImplBase
{
    virtual void* Destroy(unsigned int nFlags);   // 0x000000014005F380
    virtual void Invoke() = 0;
    virtual void GetTypeInfo() = 0;
    virtual FunctionImplBase* MoveTo(FunctionStorage& tWhere) = 0;
    virtual FunctionImplBase* CopyTo(FunctionStorage& tWhere) const = 0;
    virtual void* GetCallable() = 0;
};

struct Message_00000001411765B0
{
    void** pVtbl;                           // 0x00
    void* internal_metadata;                // 0x08
    unsigned int has_bits[1];               // 0x10
    int nCachedSize;                        // 0x14
    int f_18;                               // 0x18
    int f_1C;                               // 0x1C
    int f_20;                               // 0x20

    __forceinline Message_00000001411765B0(const Message_00000001411765B0& from) : pVtbl(g_00000001417CBF80), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = 0;
        f_1C = 0;
        f_20 = 0;
        memset(has_bits, 0, sizeof(has_bits));
        MergeFrom(from);
    }
    void MergeFrom(const Message_00000001411765B0& from);   // 0x00000001411765B0
};

struct Message_000000014119D330
{
    void** pVtbl;                           // 0x00
    void* internal_metadata;                // 0x08
    // Volatile stands in for the real type: it keeps the vtable store ahead of the call's arguments.
    void* volatile p10;                     // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20

    __forceinline Message_000000014119D330(const Message_000000014119D330& from) : pVtbl((void**)((char*)((const char*)g_00000001417CE390))), internal_metadata(nullptr)
    {
        p10 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        MergeFrom(from);
    }
    void MergeFrom(const Message_000000014119D330& from);   // 0x000000014119D330
};

struct Message_000000014119E410
{
    void** pVtbl;                           // 0x00
    void* internal_metadata;                // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    // Volatile stands in for the real type: it keeps the vtable store ahead of the call's arguments.
    void* volatile p20;                     // 0x20
    void* p28;                              // 0x28
    void* p30;                              // 0x30

    __forceinline Message_000000014119E410(const Message_000000014119E410& from) : pVtbl((void**)g_00000001417CE248), internal_metadata(nullptr)
    {
        p20 = nullptr;
        p28 = nullptr;
        p10 = nullptr;
        p18 = nullptr;
        MergeFrom(from);
    }
    void MergeFrom(const Message_000000014119E410& from);   // 0x000000014119E410
};

struct Payload_1413832F0
{
    void* aData[5];

    Payload_1413832F0(const Payload_1413832F0& o);   // 0x000000014008D6F0
};

struct Bound_14110D0E0
{
    unsigned long long nId;
    Message_00000001411765B0 tFirst;
    Message_000000014119D330 tSecond;
    Message_000000014119E410 tThird;
    Payload_1413832F0 tPayload;

    __forceinline Bound_14110D0E0(const Bound_14110D0E0& o) : nId(o.nId), tFirst(o.tFirst), tSecond(o.tSecond), tThird(o.tThird), tPayload(o.tPayload) {}
};

// The callable's captures; still abstract, so its vtable is the interface's.
struct Holder_14110D0E0 : FunctionImplBase
{
    Bound_14110D0E0 tBound;                 // 0x08

    __forceinline Holder_14110D0E0(const Bound_14110D0E0& t) : tBound(t) {}
};

struct Impl_14110D0E0 : Holder_14110D0E0
{
    __forceinline Impl_14110D0E0(const Bound_14110D0E0& t) : Holder_14110D0E0(t) {}
    void* Destroy(unsigned int nFlags) override;   // 0x0000000141110910
    void Invoke() override;   // 0x000000014110D1C0
    void GetTypeInfo() override;   // 0x0000000140643030
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x000000014110D0D0
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;
    void* GetCallable() override;   // 0x000000014005F300
};

// Copies the callable into tWhere with its captures.
// 0x000000014110D0E0
FunctionImplBase* Impl_14110D0E0::CopyTo(FunctionStorage& tWhere) const
{
    return ::new ((void*)&tWhere) Impl_14110D0E0(tBound);
}

