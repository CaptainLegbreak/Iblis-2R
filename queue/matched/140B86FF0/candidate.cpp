// iblis: std:c++17
// Sends a notification with an empty title, the object's text and its two ids to the manager's dispatcher, with an empty completion callback.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1400357E0
{
    char* pData;                                     // 0x00
    unsigned long long nSize;                        // 0x08
    unsigned long long nCapacity;                    // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                                // 0x18

    String_1400357E0(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDB0(this, pText, nLength);
    }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// The same string read through a signed capacity: negative means the local buffer.
struct String_000000014005D040
{
    char* pData;                                     // 0x00
    unsigned long long nSize;                        // 0x08
    long long nCapacity;                             // 0x10
    char aBuffer[16];                                // 0x18

    String_000000014005D040(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDB0((String_1400357E0*)this, pText, nLength);
    }
    ~String_000000014005D040()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct FunctionImplBase
{
    virtual void* Destroy(unsigned int nFlags);
};

extern void* g_000000014169F3F8[];   // 0x000000014169F3F8

#include <new>
// The empty completion callback's function object: just its vtable (0x14169F428).
struct EmptyImpl_140B86FF0
{
    void** pVtbl;
    EmptyImpl_140B86FF0() : pVtbl(g_000000014169F3F8) {}
};

struct Function_140B86FF0
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    template <class Impl>
    explicit Function_140B86FF0(Impl*) : nValue(1)
    {
        ::new ((void*)this) Impl();
    }
    FunctionImplBase* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
    ~Function_140B86FF0()
    {
        FunctionImplBase* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct TextView_140B86FF0
{
    const char* pData;       // 0x00
    unsigned long long nSize;   // 0x08
};

struct Message_140B86FF0
{
    String_000000014005D040 sTitle;   // 0x00
    String_000000014005D040 sText;    // 0x28
    int nKind;                        // 0x50
    void* pFirst;                     // 0x58
    void* pSecond;                    // 0x60

    Message_140B86FF0(const String_1400357E0& tTitle, const TextView_140B86FF0& tText, void* pA, void* pB)
        : sTitle(tTitle.pData, tTitle.nSize), sText(tText.pData, tText.nSize), nKind(1), pFirst(pA), pSecond(pB)
    {
    }
};

struct Dispatcher_140BDAC50
{
    void sub_0000000140BDAC50(const Message_140B86FF0& tMessage, Function_140B86FF0&& tCallback);   // 0x0000000140BDAC50
    void Send(const Message_140B86FF0& tMessage)
    {
        sub_0000000140BDAC50(tMessage, Function_140B86FF0((EmptyImpl_140B86FF0*)nullptr));
    }
};

struct Registry_140B8B7B0
{
    char _unk0x0[0x508980];
    Dispatcher_140BDAC50 tDispatcher;                // 0x5089B0
};
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0

struct Object_140B86FF0
{
    TextView_140B86FF0 tText;         // 0x000
    char _pad10[0x118 - 0x10];
    void* pFirst;                     // 0x118
    void* pSecond;                    // 0x120

    void sub_0000000140B86FF0();
};

// 0x0000000140B86FF0
void Object_140B86FF0::sub_0000000140B86FF0()
{
    Message_140B86FF0 tMessage(String_1400357E0("", 0), tText, pFirst, pSecond);
    sub_0000000140B8B7B0()->tDispatcher.Send(tMessage);
}
