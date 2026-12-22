typedef struct FunctionStorage FunctionStorage;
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

struct String_000000014005D060
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    String_000000014005D060(String_000000014005D060&& other);   // 0x000000014005D060
};

struct Part_141102990
{
    String_000000014005D060 tSecond;
    String_000000014005D060 tThird;
    String_000000014005D060 tFourth;

    __forceinline Part_141102990(Part_141102990&& o) : tSecond(static_cast<String_000000014005D060&&>(o.tSecond)), tThird(static_cast<String_000000014005D060&&>(o.tThird)), tFourth(static_cast<String_000000014005D060&&>(o.tFourth)) {}
};

struct Record_141102990
{
    String_000000014005D060 tFirst;
    Part_141102990 tPart;
    int nValue;
    String_000000014005D060 tFifth;
    void* pTail;

    __forceinline Record_141102990(Record_141102990&& o) : tFirst(static_cast<String_000000014005D060&&>(o.tFirst)), tPart(static_cast<Part_141102990&&>(o.tPart)), nValue(o.nValue), tFifth(static_cast<String_000000014005D060&&>(o.tFifth)), pTail(o.pTail) {}
};

struct Bound_141102990
{
    void* pOwner;                           // 0x00
    Record_141102990 tRecord;               // 0x08

    __forceinline Bound_141102990(Bound_141102990&& o) : pOwner(o.pOwner), tRecord(static_cast<Record_141102990&&>(o.tRecord)) {}
};

// The callable's captures; still abstract, so its vtable is the interface's.
struct Holder_141102990 : FunctionImplBase
{
    Bound_141102990 tBound;                 // 0x08

    __forceinline Holder_141102990(Bound_141102990&& t) : tBound(static_cast<Bound_141102990&&>(t)) {}
};

struct Impl_141102990 : Holder_141102990
{
    Impl_141102990(Bound_141102990&& t);
    void* Destroy(unsigned int nFlags) override;   // 0x0000000141102C50
    void Invoke() override;                 // 0x0000000141102900
    void GetTypeInfo() override;            // 0x0000000140854640
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000141102880
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000141102890
    void* GetCallable() override;           // 0x000000014005F300
};

// Constructor: moves the captures in, the owner and a record of five strings, a number and a pointer.
// 0x0000000141102990
Impl_141102990::Impl_141102990(Bound_141102990&& t) : Holder_141102990(static_cast<Bound_141102990&&>(t))
{
}

