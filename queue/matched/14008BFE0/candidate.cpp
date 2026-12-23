// Reports a connection attempt: when it succeeded, runs a callable that carries the source and a copy of the listener;
// otherwise shows the "can't connect to server" message box and sends the listener a message built from the source.
#include <cstring>
#include <new>

typedef unsigned long long size_t;

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(size_t nSize, size_t nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct StringView_1401EB9D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_1401EB9D0() {}
    StringView_1401EB9D0(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50

class Heap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void free(void* p);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

// An empty button callback: no target, and its storage is freed through the UI heap if one was allocated.
struct MessageOptions_140D4BA40
{
    unsigned long long n00;                             // 0x00
    unsigned long long n08;                 // 0x08
    void* pBuffer;                            // 0x10
    bool bFlag;                            // 0x18

    MessageOptions_140D4BA40() : n00(0), n08(0), pBuffer(nullptr), bFlag(true) {}
    ~MessageOptions_140D4BA40()
    {
        if (pBuffer)
            ((Heap*)((char*)&g_0000000141A87F18))->free(pBuffer);
    }
};
void sub_0000000140656520(const char* pszText, void* pButton, MessageOptions_140D4BA40* pOptions);   // 0x0000000140656520

struct Message_14008BFE0
{
    int nId;                                // 0x00
    unsigned char nFlag;                    // 0x04
    unsigned char b05;                      // 0x05
    unsigned char b06;                      // 0x06
    void* p08;                              // 0x08
};

struct Listener_14008BFE0
{
    virtual void Destroy(int nFlags);
    virtual void Handle(const Message_14008BFE0* pMessage);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// Holds one type-erased object: bit 0 set means a heap pointer, clear means the object lives in the slot itself.
struct Payload_1413832F0
{
    Tagged14005F1C0 tTagged;                // 0x00
    void* aStorage[4];                    // 0x08

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
    ~Payload_1413832F0()
    {
        Listener_14008BFE0* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }

    Listener_14008BFE0* Get()
    {
        return tTagged.bHeap ? (Listener_14008BFE0*)(tTagged.nValue & ~1ull) : (Listener_14008BFE0*)this;
    }
};
unsigned long long* sub_000000014006B8F0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014006B8F0

struct Source_14008BFE0
{
    char unk0x00[8];
    int nId;                                // 0x08
};

// What the callable captures.
struct Capture_14008BFE0
{
    Source_14008BFE0* pSource;              // 0x00
    unsigned char nFirst;                   // 0x08
    unsigned char nSecond;                  // 0x09
    Payload_1413832F0 tListener;            // 0x10

    Capture_14008BFE0(Source_14008BFE0* p, unsigned char n, const Payload_1413832F0& t)
        : pSource(p), nFirst(n), nSecond(0), tListener(t) {}
};

struct Callable_14008BFE0
{
    virtual void Destroy(int nFlags);
    virtual void Call();
};

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141718BE8[];   // 0x0000000141718BE8

struct Holder_14008BFE0
{
    void** pVtbl;                           // 0x00
    Source_14008BFE0* pSource;              // 0x08
    unsigned char nFirst;                   // 0x10
    unsigned char nSecond;                  // 0x11
    unsigned long long aListener[5];        // 0x18

    Holder_14008BFE0(Capture_14008BFE0&& t)
    {
        pVtbl = g_0000000141717548;
        Capture_14008BFE0* pTo = (Capture_14008BFE0*)&pSource;
        pTo->pSource = t.pSource;
        pTo->nFirst = t.nFirst;
        pTo->nSecond = t.nSecond;
        sub_000000014006B8F0(aListener, &t.tListener.tTagged.nValue);
        pVtbl = g_0000000141718BE8;
    }
};

struct Slot_14008BFE0
{
    Tagged14005F1C0 tTagged;                // 0x00
    char aStorage[0x20];                    // 0x08

    Callable_14008BFE0* Get()
    {
        return (*(const unsigned char*)&tTagged.nValue & 1) ? (Callable_14008BFE0*)(tTagged.nValue & ~1ull) : (Callable_14008BFE0*)this;
    }
};

struct Function_14008BFE0
{
    Slot_14008BFE0 tSlot;                   // 0x00

    Function_14008BFE0(Capture_14008BFE0&& t)
    {
        tSlot.tTagged.nValue = 1;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAlloc)(IAllocator_415AEB00*, size_t, size_t) = (*(void* (***)(IAllocator_415AEB00*, size_t, size_t))pAllocator)[1];
        void* pWhere = pfnAlloc(pAllocator, sizeof(Holder_14008BFE0), 16);
        if (pWhere != this)
            tSlot.tTagged.nValue = (unsigned long long)pWhere | 1;
        new (pWhere) Holder_14008BFE0((Capture_14008BFE0&&)t);
    }
    ~Function_14008BFE0()
    {
        Callable_14008BFE0* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0(&tSlot.tTagged);
        }
    }
    Callable_14008BFE0* Get() { return tSlot.Get(); }
    void operator()() { if (Get()) Get()->Call(); }
};

struct Owner_14008BFE0
{
    unsigned char nFlag;                    // 0x00
    Source_14008BFE0* pSource;              // 0x08
    Payload_1413832F0 tListener;            // 0x10
};

// 0x000000014008BFE0
void sub_000000014008BFE0(Owner_14008BFE0* pThis)
{
    StringView_1401EB9D0 tKey;
    if (pThis->nFlag)
    {
        Function_14008BFE0 tCall(Capture_14008BFE0(pThis->pSource, pThis->nFlag, pThis->tListener));
        tCall();
    }
    else
    {
        {
            MessageOptions_140D4BA40 tCallback;
            tKey = StringView_1401EB9D0("strOk", 5);
            void* pButton = sub_00000001404C3C50(&tKey);
            tKey = StringView_1401EB9D0("strcantconnectserver", 0x14);
            void* pText = sub_00000001404C3C50(&tKey);
            sub_0000000140656520((const char*)pText, pButton, &tCallback);
        }
        Message_14008BFE0 tMessage;
        tMessage.nId = pThis->pSource->nId;
        tMessage.nFlag = pThis->nFlag;
        tMessage.b05 = 0;
        tMessage.b06 = 1;
        tMessage.p08 = nullptr;
        pThis->tListener.Get()->Handle(&tMessage);
    }
}
