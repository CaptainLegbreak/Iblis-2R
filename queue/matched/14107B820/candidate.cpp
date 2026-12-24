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
    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }

    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

struct Listener_14107B820;
typedef void (*NotifyFn_14107B820)(Listener_14107B820* pThis, int nId, int nReason, String_1400357E0* pText);
struct ListenerVtbl_14107B820
{
    void (*pfnDeletingDestructor)(Listener_14107B820* pThis, unsigned int nFlags);   // 0x00
    void* apSlots[11];
    NotifyFn_14107B820 pfnNotify;                                                     // 0x60
};
struct Listener_14107B820
{
    ListenerVtbl_14107B820* pVtbl;
};

struct Owner_14107B820
{
    char unk0x00[0x48];
    Listener_14107B820* pListener;          // 0x48
    int nId;                                // 0x50
};

// Detaches the owner's listener, tells it why (with an empty text) and deletes it. Nothing for reason 0.
// 0x000000014107B820
void sub_000000014107B820(Owner_14107B820* pOwner, int nReason)
{
    struct { Listener_14107B820* v; } pListenerHeld;   // non-original: a one-member struct decides the register
    pListenerHeld.v = pOwner->pListener;
    if (!pListenerHeld.v || !nReason)
        return;
    pOwner->pListener = nullptr;
    NotifyFn_14107B820 pfnNotify = pListenerHeld.v->pVtbl->pfnNotify;
    {
        String_1400357E0 tText("", 0);
        pfnNotify(pListenerHeld.v, pOwner->nId, nReason, &tText);
    }
    pListenerHeld.v->pVtbl->pfnDeletingDestructor(pListenerHeld.v, 1);
}
