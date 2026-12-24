extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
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
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
extern char g_00000001416F4D10[];    // 0x00000001416F4D10
struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pThis, Storage_14006E5A0* pOther);   // 0x000000014006E5A0

struct Message_00000001410F1350
{
    void** pVtbl;                           // 0x00
    void* internal_metadata;                // 0x08
    unsigned int has_bits[1];               // 0x10
    int nCachedSize;                        // 0x14
    int f_18;                               // 0x18
    int f_1C;                               // 0x1C

    __forceinline Message_00000001410F1350(const Message_00000001410F1350& from) : pVtbl(g_00000001416DE3E8), internal_metadata(nullptr)
    {
        nCachedSize = 0;
        f_18 = 0;
        memset(has_bits, 0, sizeof(has_bits));
        MergeFrom(from);
    }
    void MergeFrom(const Message_00000001410F1350& from);   // 0x00000001410F1350
};

struct Message_00000001411A9510
{
    void** pVtbl;                           // 0x00
    void* internal_metadata;                // 0x08
    unsigned int has_bits[1];               // 0x10
    int nCachedSize;                        // 0x14
    // Volatile stands in for the real type, which is unknown: it is what keeps
    // the vtable store ahead of the call's arguments.
    void* volatile f_18;                    // 0x18

    __forceinline Message_00000001411A9510(const Message_00000001411A9510& from) : pVtbl((void**)g_00000001416F4D10), internal_metadata(nullptr)
    {
        has_bits[0] = 0;
        nCachedSize = 0;
        f_18 = nullptr;
        MergeFrom(from);
    }
    void MergeFrom(const Message_00000001411A9510& from);   // 0x00000001411A9510
};

struct Function_141075680
{
    unsigned long long nValue;              // 0x00
    unsigned long long aInline[4];          // 0x08

    __forceinline Function_141075680(const Function_141075680& other) : nValue(1) { sub_000000014006E5A0((Storage_14006E5A0*)&nValue, (Storage_14006E5A0*)&other.nValue); }
};

struct Bound_141075680
{
    Message_00000001410F1350 tFirst;        // 0x00
    Message_00000001411A9510 tSecond;       // 0x20
    Function_141075680 tFunction;           // 0x40

    __forceinline Bound_141075680(const Bound_141075680& o) : tFirst(o.tFirst), tSecond(o.tSecond), tFunction(o.tFunction) {}
};

// The callable's captures; still abstract, so its vtable is the interface's.
struct Holder_141075680 : FunctionImplBase
{
    Bound_141075680 tBound;                 // 0x08

    __forceinline Holder_141075680(const Bound_141075680& t) : tBound(t) {}
};

struct Impl_141075680 : Holder_141075680
{
    __forceinline Impl_141075680(const Bound_141075680& t) : Holder_141075680(t) {}
    void* Destroy(unsigned int nFlags) override;   // 0x0000000141075AE0
    void Invoke() override;                 // 0x0000000141075570
    void GetTypeInfo() override;            // 0x0000000140BF1E70
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000141075670
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;
    void* GetCallable() override;           // 0x000000014005F0E0
};

// Copies the callable into tWhere: two messages and the function to call.
// 0x0000000141075680
FunctionImplBase* Impl_141075680::CopyTo(FunctionStorage& tWhere) const
{
    return ::new ((void*)&tWhere) Impl_141075680(tBound);
}

