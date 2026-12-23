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
    String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }

    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct Listener_1410FFDD0;
typedef void (*NotifyFn_1410FFDD0)(Listener_1410FFDD0* pThis, int nId, int nReason, String_140035890* pText);
struct ListenerVtbl_1410FFDD0
{
    void (*pfnDeletingDestructor)(Listener_1410FFDD0* pThis, unsigned int nFlags);   // 0x00
    void* apSlots[11];
    NotifyFn_1410FFDD0 pfnNotify;                                                     // 0x60
};
struct Listener_1410FFDD0
{
    ListenerVtbl_1410FFDD0* pVtbl;
};

struct Owner_1410FFDD0
{
    char unk0x00[0x48];
    Listener_1410FFDD0* pListener;          // 0x48
    int nId;                                // 0x50
};

// Detaches the owner's listener, tells it why (with an empty text) and deletes it. Nothing for reason 0.
// 0x00000001410FFDD0
void sub_00000001410FFDD0(Owner_1410FFDD0* pOwner, int nReason)
{
    struct { Listener_1410FFDD0* v; } pListenerHeld;   // non-original: a one-member struct decides the register
    pListenerHeld.v = pOwner->pListener;
    if (!pListenerHeld.v || !nReason)
        return;
    pOwner->pListener = nullptr;
    NotifyFn_1410FFDD0 pfnNotify = pListenerHeld.v->pVtbl->pfnNotify;
    {
        String_140035890 tText(g_00000001415F6C40, 0);
        pfnNotify(pListenerHeld.v, pOwner->nId, nReason, &tText);
    }
    pListenerHeld.v->pVtbl->pfnDeletingDestructor(pListenerHeld.v, 1);
}
