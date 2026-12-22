// iblis: std:c++17
#include <new>
// iblis: eh:sc
struct Callable_1413881D0
{
    virtual void Destroy(bool bFree) = 0;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

extern const char g_0000000141800E00[];   // 0x0000000141800E00
// iblis: differs this unit declares it on its own view of the same types
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct Session_141386F30;
void sub_0000000141386F30(Session_141386F30* pThis);   // 0x0000000141386F30

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_1413881D0
{
    alignas(8) char abStorage[0x28];
    Function_1413881D0(const void* pVtbl, void* pCapture)
    {
        *(const void**)abStorage = pVtbl;
        *(void**)(abStorage + 8) = pCapture;
    }
    // non-original: the callable's destructor, called by hand (the original has no unwind entry for it)
    void Destroy()
    {
        Callable_1413881D0* pTarget = ((Tagged14005F1C0*)this)->bHeap ? (Callable_1413881D0*)(*(unsigned long long*)abStorage & ~1ull) : (Callable_1413881D0*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

// A message id passed packed in one register: the low half is its type, the high half its number.
inline unsigned long long MakeMessageId_1413881D0(unsigned int nType, unsigned int nId)
{
    return (unsigned long long)nId << 32 | nType;
}

struct Notifier_1413881D0
{
    virtual void Slot0();
    virtual void Show(unsigned long long nMessageId, const char* pszText);
    virtual void Hide();
};

struct Owner_1413881D0;
struct Service_1413881D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Request(void* pKey, void* pArg, Function_1413881D0&& tCallback) noexcept;
};

struct Owner_1413881D0
{
    char pad00[0x48];
    Service_1413881D0* pService;            // 0x48
    char pad50[8];
    Notifier_1413881D0 tNotifier;           // 0x58
    char pad60[0x88 - 0x60];
    bool bActive;                           // 0x88
    char pad89[0x108 - 0x89];
    void* pArg;                             // 0x108
    char pad110[8];
    void* pKey;                             // 0x118
};

struct Handler_1413881D0
{
    void* pVtbl;
    Owner_1413881D0* pOwner;                // 0x08

    void sub_00000001413881D0(void* pSender, const bool* pbValue);
};

// 0x00000001413881D0
void Handler_1413881D0::sub_00000001413881D0(void* pSender, const bool* pbValue)
{
    struct { alignas(8) char abStorage[0x28]; } tStorage;
    if (*pbValue)
    {
        pOwner->bActive = true;
        pOwner->tNotifier.Hide();
        // non-original: __restrict, gives the original's order of loads and stores
        Owner_1413881D0* __restrict pTarget = pOwner;
        Function_1413881D0* pCallback = (Function_1413881D0*)tStorage.abStorage;
        pTarget->pService->Request(pTarget->pKey, pTarget->pArg, static_cast<Function_1413881D0&&>(*new (pCallback) Function_1413881D0(g_0000000141800E00, pTarget)));
        pCallback->Destroy();
    }
    else if (pOwner->bActive)
        sub_0000000141386F30((Session_141386F30*)pOwner);
    else
    {
        pOwner->tNotifier.Show(MakeMessageId_1413881D0(9, 5), g_00000001415F6C40);
    }
}
