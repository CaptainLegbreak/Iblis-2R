extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
extern void* g_00000001416DE220[];   // 0x00000001416DE220
extern void* g_00000001416E0F88[];   // 0x00000001416E0F88
extern char g_00000001416E0E48[];   // 0x00000001416E0E48

#include <new>
struct FunctionStorage;
extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C
// iblis: differs the compiler declares _purecall as int(); it is the pure-call slot marker only
// Slot 0 stands for the compiler's deleting destructor.
struct FunctionImplBase
{
    virtual void* Destroy(unsigned int nFlags);   // 0x000000014005F160
    virtual void Invoke() = 0;
    virtual void GetTypeInfo() = 0;
    virtual FunctionImplBase* MoveTo(FunctionStorage& tWhere) = 0;
    virtual FunctionImplBase* CopyTo(FunctionStorage& tWhere) const = 0;
    virtual void* GetCallable() = 0;
};

struct Message_00000001410F2100
{
    void** pVtbl;                           // 0x00
    void* internal_metadata;                // 0x08
    unsigned int has_bits[1];               // 0x10
    int nCachedSize;                        // 0x14
    int f_18;                               // 0x18
    int f_1C;                               // 0x1C
    int f_20;                               // 0x20

    __forceinline Message_00000001410F2100(const Message_00000001410F2100& from) : pVtbl(g_00000001416DE220), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = 0;
        f_1C = 0;
        f_20 = 0;
        memset(has_bits, 0, sizeof(has_bits));
        MergeFrom(from);
    }
    void MergeFrom(const Message_00000001410F2100& from);   // 0x00000001410F2100
};

struct Message_0000000141118C70
{
    void** pVtbl;                           // 0x00
    void* internal_metadata;                // 0x08
    // Volatile stands in for the real type: it keeps the vtable store ahead of the call's arguments.
    void* volatile p10;                     // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20

    __forceinline Message_0000000141118C70(const Message_0000000141118C70& from) : pVtbl((void**)((char*)((const char*)g_00000001416E0F88))), internal_metadata(nullptr)
    {
        p10 = nullptr;
        p18 = nullptr;
        p20 = nullptr;
        MergeFrom(from);
    }
    void MergeFrom(const Message_0000000141118C70& from);   // 0x0000000141118C70
};

struct Message_0000000141119D50
{
    void** pVtbl;                           // 0x00
    void* internal_metadata;                // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    // Volatile stands in for the real type: it keeps the vtable store ahead of the call's arguments.
    void* volatile p20;                     // 0x20
    void* p28;                              // 0x28
    void* p30;                              // 0x30

    __forceinline Message_0000000141119D50(const Message_0000000141119D50& from) : pVtbl((void**)g_00000001416E0E48), internal_metadata(nullptr)
    {
        p20 = nullptr;
        p28 = nullptr;
        p10 = nullptr;
        p18 = nullptr;
        MergeFrom(from);
    }
    void MergeFrom(const Message_0000000141119D50& from);   // 0x0000000141119D50
};

struct Payload_1412F4B00
{
    void* aData[5];

    Payload_1412F4B00(const Payload_1412F4B00& o);   // 0x000000014007E0E0
};

struct Bound_141088D20
{
    unsigned long long nId;
    Message_00000001410F2100 tFirst;
    Message_0000000141118C70 tSecond;
    Message_0000000141119D50 tThird;
    Payload_1412F4B00 tPayload;

    __forceinline Bound_141088D20(const Bound_141088D20& o) : nId(o.nId), tFirst(o.tFirst), tSecond(o.tSecond), tThird(o.tThird), tPayload(o.tPayload) {}
};

// The callable's captures; still abstract, so its vtable is the interface's.
struct Holder_141088D20 : FunctionImplBase
{
    Bound_141088D20 tBound;                 // 0x08

    __forceinline Holder_141088D20(const Bound_141088D20& t) : tBound(t) {}
};

struct Impl_141088D20 : Holder_141088D20
{
    __forceinline Impl_141088D20(const Bound_141088D20& t) : Holder_141088D20(t) {}
    void* Destroy(unsigned int nFlags) override;   // 0x000000014108C530
    void Invoke() override;   // 0x0000000141088E00
    void GetTypeInfo() override;   // 0x00000001405D36C0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000141088D10
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;
    void* GetCallable() override;   // 0x000000014005F0E0
};

// Copies the callable into tWhere with its captures.
// 0x0000000141088D20
FunctionImplBase* Impl_141088D20::CopyTo(FunctionStorage& tWhere) const
{
    return ::new ((void*)&tWhere) Impl_141088D20(tBound);
}

