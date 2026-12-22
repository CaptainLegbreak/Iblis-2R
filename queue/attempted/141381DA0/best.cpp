struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    __forceinline String_140035890(const char* pText, unsigned long long nLength);
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
__forceinline String_140035890::String_140035890(const char* pText, unsigned long long nLength)
{
    sub_000000014005CDA0(this, pText, nLength);
}
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Held_140064BE0
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Release();
};

extern void* g_0000000141800018[];   // 0x0000000141800018

// A small-buffer callable holding a one-pointer capture.
struct Function_141381DA0
{
    Tagged14005F1C0 tTagged;                // 0x00
    void* aStorage[4];                      // 0x08

    Function_141381DA0(void* pCapture)
    {
        aStorage[0] = pCapture;
        *(void***)&tTagged = g_0000000141800018;
    }
    ~Function_141381DA0()
    {
        Held_140064BE0* pHeld = tTagged.bHeap ? (Held_140064BE0*)(tTagged.nValue & ~1ull) : (Held_140064BE0*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};

struct Timers_141381DA0
{
    virtual void Vf0(); virtual void Vf1(); virtual void Vf2();
    virtual long long Schedule(const String_140035890& tName, int nDelay, const Function_141381DA0& tCallback);   // 0x18
    virtual void Cancel(long long nTimer);                                                           // 0x20
};

struct Session_141381DA0;
void sub_0000000141381A80(Session_141381DA0* pSession);   // 0x0000000141381A80

// The session's keep-alive part (at +8 in the session; offsets here are from this part).
struct KeepAlive_141381DA0
{
    char pad000[0x20];
    Timers_141381DA0* pTimers;              // 0x20
    char pad028[0x2F1 - 0x28];
    bool bArmed;                            // 0x2F1
    char pad2F2[0x308 - 0x2F2];
    long long nTimer;                       // 0x308
};

// Re-arms the session's 15-minute timer (cancelling the old one), then runs 0x141381A80 on the session.
// 0x0000000141381DA0
void sub_0000000141381DA0(KeepAlive_141381DA0* pThis)
{
    pThis->bArmed = true;
    pThis->pTimers->Cancel(pThis->nTimer);
    Session_141381DA0* pSession = (Session_141381DA0*)((char*)pThis - 8);
    Timers_141381DA0* pTimers = pThis->pTimers;
    pThis->nTimer = pTimers->Schedule(String_140035890(g_00000001415F6C40, 0), 900000, Function_141381DA0(pSession));
    sub_0000000141381A80(pSession);
}
