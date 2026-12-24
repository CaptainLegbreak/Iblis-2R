typedef struct FunctionStorage FunctionStorage;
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

struct String_000000014005D040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    String_000000014005D040(String_000000014005D040&& other);   // 0x000000014005D040
};

struct Part_14107E5D0
{
    String_000000014005D040 tSecond;
    String_000000014005D040 tThird;
    String_000000014005D040 tFourth;

    __forceinline Part_14107E5D0(Part_14107E5D0&& o) : tSecond(static_cast<String_000000014005D040&&>(o.tSecond)), tThird(static_cast<String_000000014005D040&&>(o.tThird)), tFourth(static_cast<String_000000014005D040&&>(o.tFourth)) {}
};

struct Record_14107E5D0
{
    String_000000014005D040 tFirst;
    Part_14107E5D0 tPart;
    int nValue;
    String_000000014005D040 tFifth;
    void* pTail;

    __forceinline Record_14107E5D0(Record_14107E5D0&& o) : tFirst(static_cast<String_000000014005D040&&>(o.tFirst)), tPart(static_cast<Part_14107E5D0&&>(o.tPart)), nValue(o.nValue), tFifth(static_cast<String_000000014005D040&&>(o.tFifth)), pTail(o.pTail) {}
};

struct Bound_14107E5D0
{
    void* pOwner;                           // 0x00
    Record_14107E5D0 tRecord;               // 0x08

    __forceinline Bound_14107E5D0(Bound_14107E5D0&& o) : pOwner(o.pOwner), tRecord(static_cast<Record_14107E5D0&&>(o.tRecord)) {}
};

// The callable's captures; still abstract, so its vtable is the interface's.
struct Holder_14107E5D0 : FunctionImplBase
{
    Bound_14107E5D0 tBound;                 // 0x08

    __forceinline Holder_14107E5D0(Bound_14107E5D0&& t) : tBound(static_cast<Bound_14107E5D0&&>(t)) {}
};

struct Impl_14107E5D0 : Holder_14107E5D0
{
    Impl_14107E5D0(Bound_14107E5D0&& t);
    void* Destroy(unsigned int nFlags) override;   // 0x000000014107E890
    void Invoke() override;                 // 0x000000014107E540
    void GetTypeInfo() override;            // 0x00000001407E3490
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x000000014107E4C0
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x000000014107E4D0
    void* GetCallable() override;           // 0x000000014005F0E0
};

// Constructor: moves the captures in, the owner and a record of five strings, a number and a pointer.
// 0x000000014107E5D0
Impl_14107E5D0::Impl_14107E5D0(Bound_14107E5D0&& t) : Holder_14107E5D0(static_cast<Bound_14107E5D0&&>(t))
{
}

