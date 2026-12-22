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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140035890
{
    char* pData;                                     // 0x00
    unsigned long long nSize;                        // 0x08
    unsigned long long nCapacity;                    // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                                // 0x18

    String_140035890(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0(this, pText, nLength);
    }
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// The same string read through a signed capacity: negative means the local buffer.
struct String_000000014005D060
{
    char* pData;                                     // 0x00
    unsigned long long nSize;                        // 0x08
    long long nCapacity;                             // 0x10
    char aBuffer[16];                                // 0x18

    String_000000014005D060(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0((String_140035890*)this, pText, nLength);
    }
    ~String_000000014005D060()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct FunctionImplBase
{
    virtual void* Destroy(unsigned int nFlags);
};

extern void* g_000000014178C8F8[];   // 0x000000014178C8F8

#include <new>
// The empty completion callback's function object: just its vtable (0x14178C928).
struct EmptyImpl_140C01BE0
{
    void** pVtbl;
    EmptyImpl_140C01BE0() : pVtbl(g_000000014178C8F8) {}
};

struct Function_140C01BE0
{
    unsigned long long nValue;
    unsigned long long aInline[4];

    template <class Impl>
    explicit Function_140C01BE0(Impl*) : nValue(1)
    {
        ::new ((void*)this) Impl();
    }
    FunctionImplBase* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (FunctionImplBase*)(nValue & ~1ull) : (FunctionImplBase*)this;
    }
    ~Function_140C01BE0()
    {
        FunctionImplBase* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct TextView_140C01BE0
{
    const char* pData;       // 0x00
    unsigned long long nSize;   // 0x08
};

struct Message_140C01BE0
{
    String_000000014005D060 sTitle;   // 0x00
    String_000000014005D060 sText;    // 0x28
    int nKind;                        // 0x50
    void* pFirst;                     // 0x58
    void* pSecond;                    // 0x60

    Message_140C01BE0(const String_140035890& tTitle, const TextView_140C01BE0& tText, void* pA, void* pB)
        : sTitle(tTitle.pData, tTitle.nSize), sText(tText.pData, tText.nSize), nKind(1), pFirst(pA), pSecond(pB)
    {
    }
};

struct Dispatcher_140C56050
{
    void sub_0000000140C56050(const Message_140C01BE0& tMessage, Function_140C01BE0&& tCallback);   // 0x0000000140C56050
    void Send(const Message_140C01BE0& tMessage)
    {
        sub_0000000140C56050(tMessage, Function_140C01BE0((EmptyImpl_140C01BE0*)nullptr));
    }
};

struct Registry_140C062C0
{
    char _unk0x0[0x5089B0];
    Dispatcher_140C56050 tDispatcher;                // 0x5089B0
};
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

struct Object_140C01BE0
{
    TextView_140C01BE0 tText;         // 0x000
    char _pad10[0x118 - 0x10];
    void* pFirst;                     // 0x118
    void* pSecond;                    // 0x120

    void sub_0000000140C01BE0();
};

// 0x0000000140C01BE0
void Object_140C01BE0::sub_0000000140C01BE0()
{
    Message_140C01BE0 tMessage(String_140035890(g_00000001415F6C40, 0), tText, pFirst, pSecond);
    sub_0000000140C062C0()->tDispatcher.Send(tMessage);
}
