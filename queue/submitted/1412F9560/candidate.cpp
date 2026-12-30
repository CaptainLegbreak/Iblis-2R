// iblis: std:c++17
#include <new>
// iblis: eh:sc
struct Callable_1412F9560
{
    virtual void Destroy(bool bFree) = 0;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

extern void* g_0000000141713D20[];   // 0x0000000141713D20

struct Session_1412F82B0;
void sub_00000001412F82B0(Session_1412F82B0* pThis);   // 0x00000001412F82B0

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_1412F9560
{
    alignas(8) char abStorage[0x28];
    Function_1412F9560(const void* pVtbl, void* pCapture)
    {
        *(const void**)abStorage = pVtbl;
        *(void**)(abStorage + 8) = pCapture;
    }
    // non-original: the callable's destructor, called by hand (the original has no unwind entry for it)
    void Destroy()
    {
        Callable_1412F9560* pTarget = ((Tagged14005F1C0*)this)->bHeap ? (Callable_1412F9560*)(*(unsigned long long*)abStorage & ~1ull) : (Callable_1412F9560*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

// A message id passed packed in one register: the low half is its type, the high half its number.
inline unsigned long long MakeMessageId_1412F9560(unsigned int nType, unsigned int nId)
{
    return (unsigned long long)nId << 32 | nType;
}

struct Notifier_1412F9560
{
    virtual void Slot0();
    virtual void Show(unsigned long long nMessageId, const char* pszText);
    virtual void Hide();
};

struct Owner_1412F9560;
struct Service_1412F9560
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Request(void* pKey, void* pArg, Function_1412F9560&& tCallback) noexcept;
};

struct Owner_1412F9560
{
    char pad00[0x48];
    Service_1412F9560* pService;            // 0x48
    char pad50[8];
    Notifier_1412F9560 tNotifier;           // 0x58
    char pad60[0x90 - 0x60];
    bool bActive;                           // 0x90
    char pad91[0x110 - 0x91];
    void* pArg;                             // 0x110
    char pad118[8];
    void* pKey;                             // 0x120
};

struct Handler_1412F9560
{
    void* pVtbl;
    Owner_1412F9560* pOwner;                // 0x08

    void sub_00000001412F9560(void* pSender, const bool* pbValue);
};

// 0x00000001412F9560
void Handler_1412F9560::sub_00000001412F9560(void* pSender, const bool* pbValue)
{
    struct { alignas(8) char abStorage[0x28]; } tStorage;
    if (*pbValue)
    {
        pOwner->bActive = true;
        pOwner->tNotifier.Hide();
        // non-original: `__restrict` on pTarget says what link-time code generation knew. Proof that nothing else here overlaps *pTarget:
        // until its last use, the arguments of Request, the only memory written is tStorage, this function's own local. Its address
        // is first given away by that very call (0x1412F95CA), and the owner, reached through this handler, existed before the function
        // was entered. The owner's fields are read at +48h, +110h and +120h and never written meanwhile.
        Owner_1412F9560* __restrict pTarget = pOwner;
        Function_1412F9560* pCallback = (Function_1412F9560*)tStorage.abStorage;
        pTarget->pService->Request(pTarget->pKey, pTarget->pArg, static_cast<Function_1412F9560&&>(*new (pCallback) Function_1412F9560((const char*)g_0000000141713D20, pTarget)));
        pCallback->Destroy();
    }
    else if (pOwner->bActive)
        sub_00000001412F82B0((Session_1412F82B0*)pOwner);
    else
    {
        pOwner->tNotifier.Show(MakeMessageId_1412F9560(9, 5), "[INTERNAL] Failed to announce");
    }
}
