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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aInline[0x10];                     // 0x18

    __forceinline String_1400357E0() { nSize = 0; pData = aInline;
        *(unsigned long long*)((char*)this + 0x10) = 0x800000000000000Full;
        aInline[0] = 0;
    }
    __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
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
    virtual void* Destroy(unsigned int nFlags);   // 0x000000014005F160
    virtual void Invoke() = 0;
    virtual void GetTypeInfo() = 0;
    virtual FunctionImplBase* CopyTo(FunctionStorage& tWhere) const = 0;
    virtual FunctionImplBase* MoveTo(FunctionStorage& tWhere) = 0;
    virtual void* GetCallable() = 0;
};
extern "C" int __cdecl _purecall();   // 0x00000001414E0E0C
// iblis: differs the compiler declares _purecall as int(); it is the pure-call slot marker only

struct FunctionImpl_140BC46E0 : FunctionImplBase
{
    void* Destroy(unsigned int nFlags) override;   // 0x000000014005F110
    void Invoke() override;   // 0x0000000140B96130
    void GetTypeInfo() override;   // 0x0000000140066BF0
    FunctionImplBase* CopyTo(FunctionStorage& tWhere) const override;   // 0x0000000140B96120
    FunctionImplBase* MoveTo(FunctionStorage& tWhere) override;   // 0x0000000140B96120
    void* GetCallable() override;   // 0x000000014005F0E0
};

// A type-erased callable: bit 0 set means the slot holds a heap pointer (1 alone is empty); clear means the object
// lives in the slot itself.
struct Function_14007FF80
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    FunctionImplBase* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
    __forceinline Function_14007FF80() : nValue(1) { ::new ((void*)this) FunctionImpl_140BC46E0(); }
    ~Function_14007FF80()
    {
        FunctionImplBase* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0

struct Client_140BDA6E0
{
    static __forceinline Client_140BDA6E0* Get() { return (Client_140BDA6E0*)((char*)sub_0000000140B8B7B0() + 0x5089B0); }
    __forceinline void Send(const String_1400357E0& t) { sub_0000000140BDA6E0(t, Function_14007FF80()); }
    void sub_0000000140BDA6E0(const String_1400357E0& tName, Function_14007FF80&& tCallback);   // 0x0000000140BDA6E0
};

struct Command_140BC5470;
struct String_140BC5470;
struct Command_140C057E0;
struct String_140C057E0;
bool sub_0000000140C057E0(Command_140C057E0* pCommand, String_140C057E0* pName, void* pRest, unsigned long long nUnused);   // 0x0000000140C057E0

// The friends command that takes only a player name: hands the found id to the friends service.
// 0x0000000140BC46E0
void sub_0000000140BC46E0(Command_140BC5470* pCommand)
{
    String_1400357E0 tName;
    String_1400357E0 tId;
    if (sub_0000000140C057E0((Command_140C057E0*)pCommand, (String_140C057E0*)&tName, &tId, 0))
        Client_140BDA6E0::Get()->Send(tId);
}
