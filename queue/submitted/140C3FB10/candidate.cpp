// iblis: std:c++17
typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aInline[0x10];                     // 0x18

    __forceinline String_140035890() { nSize = 0; pData = aInline;
        *(unsigned long long*)((char*)this + 0x10) = 0x800000000000000Full;
        aInline[0] = 0;
    }
    __forceinline ~String_140035890()
    {
        if (!bNotOwned)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct FunctionStorage
{
    unsigned long long aStorage[8];
};

// Slot 0 stands for the compiler's deleting destructor.
struct FunctionImplBase
{
    virtual void* Destroy(unsigned int nFlags);   // 0x000000014005F380
    virtual void Invoke() = 0;
    virtual void GetTypeInfo() = 0;
    virtual FunctionImplBase* CopyTo(FunctionStorage& tWhere) const = 0;
    virtual FunctionImplBase* MoveTo(FunctionStorage& tWhere) = 0;
    virtual void* GetCallable() = 0;
};
extern "C" int __cdecl _purecall();   // 0x000000014156F44C
// iblis: differs the compiler declares _purecall as int(); it is the pure-call slot marker only

struct FunctionImpl_140C3FB10 : FunctionImplBase
{
    void* Destroy(unsigned int nFlags) override;   // 0x000000014005F330
    void Invoke() override;   // 0x0000000140C10DF0
    void GetTypeInfo() override;   // 0x000000014006C580
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000140C10DE0
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000140C10DE0
    void* GetCallable() override;   // 0x000000014005F300
};

// A type-erased callable: bit 0 set means the slot holds a heap pointer (1 alone is empty); clear means the object
// lives in the slot itself.
struct Function_14008F8C0
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    FunctionImplBase* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
    __forceinline Function_14008F8C0() : nValue(1) { ::new ((void*)this) FunctionImpl_140C3FB10(); }
    ~Function_14008F8C0()
    {
        FunctionImplBase* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

struct Client_140C55AE0
{
    static __forceinline Client_140C55AE0* Get() { return (Client_140C55AE0*)((char*)sub_0000000140C062C0() + 0x5089B0); }
    __forceinline void Send(const String_140035890& t) { sub_0000000140C55AE0(t, Function_14008F8C0()); }
    void sub_0000000140C55AE0(const String_140035890& tName, Function_14008F8C0&& tCallback);   // 0x0000000140C55AE0
};

struct Command_140C408A0;
struct String_140C408A0;
struct Command_140C81110;
struct String_140C81110;
bool sub_0000000140C81110(Command_140C81110* pCommand, String_140C81110* pName, void* pRest, unsigned long long nUnused);   // 0x0000000140C81110

// The friends command that takes only a player name: hands the found id to the friends service.
// 0x0000000140C3FB10
void sub_0000000140C3FB10(Command_140C408A0* pCommand)
{
    String_140035890 tName;
    String_140035890 tId;
    if (sub_0000000140C81110((Command_140C81110*)pCommand, (String_140C81110*)&tName, &tId, 0))
        Client_140C55AE0::Get()->Send(tId);
}
