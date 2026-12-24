// iblis: std:c++17
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
bool sub_0000000140BA7B60(void* pThis, int nState);   // 0x0000000140BA7B60
// iblis: differs the caller hands over the state it asks about, which the function doesn't read

struct Account_14047A310;
void sub_000000014047A310(Account_14047A310* pAccount);   // 0x000000014047A310

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct TaggedSlot14007E4D0 { unsigned long long nValue; };
void sub_000000014007E4D0(TaggedSlot14007E4D0* pSlot);   // 0x000000014007E4D0
struct Storage_14006E5A0 { unsigned long long aWords[5]; };
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct Target_14047ABE0 { virtual void Destroy(unsigned int nFlags); };
extern void* g_000000014162DF40[];   // 0x000000014162DF40
extern const char g_000000014162CCD8[];   // 0x000000014162CCD8

// A small-buffer callable: bit 0 of its first word marks a heap object.
struct Callback_14047ABE0
{
    unsigned long long nValue;              // 0x00
    char aInline[0x20];                     // 0x08

    Callback_14047ABE0(void (*pfn)(Account_14047A310*))
    {
        *(void**)aInline = (void*)pfn;
        nValue = (unsigned long long)g_000000014162DF40;
    }
    ~Callback_14047ABE0() { sub_000000014007E4D0((TaggedSlot14007E4D0*)this); }

    Target_14047ABE0* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (Target_14047ABE0*)(nValue & ~1ull) : (Target_14047ABE0*)this;
    }
    Callback_14047ABE0& operator=(const Callback_14047ABE0& tOther)
    {
        if (&tOther != this)
        {
            Target_14047ABE0* pTarget = Get();
            if (pTarget)
            {
                pTarget->Destroy(0);
                sub_000000014005EF70((Tagged14005F1C0*)this);
            }
            sub_000000014006E5A0((Storage_14006E5A0*)this, (Storage_14006E5A0*)&tOther);
        }
        return *this;
    }
};
extern Tagged14005F1C0 g_00000001419034E8;   // 0x00000001419034E8

struct Argument_14047ABE0
{
    const void* pVtbl;                      // 0x00
    unsigned int nType;                     // 0x08
    unsigned long long nMask;               // 0x10
    Callback_14047ABE0 tCallback;           // 0x18

    Argument_14047ABE0(unsigned int n, void (*pfn)(Account_14047A310*)) : nType(n), nMask(0x7FFFFFFFFFFFFFFFull), tCallback(pfn) { pVtbl = g_000000014162CCD8; }
    ~Argument_14047ABE0() { pVtbl = g_000000014162CCD8; }
};
struct Signal_140120330;
struct Argument_140120330;
void sub_0000000140BA8100(Signal_140120330* pSignal, Argument_140120330* pArgument);   // 0x0000000140BA8100

extern bool g_0000000141C813C9;   // 0x0000000141C813C9
extern bool g_0000000141C813CA;   // 0x0000000141C813CA
extern bool g_0000000141C813CB;   // 0x0000000141C813CB
extern bool g_0000000141C79063;   // 0x0000000141C79063

// Asks the account service once and keeps the callback for the answer; without a connection the flags are reset.
// 0x000000014047ABE0
void sub_000000014047ABE0(Callback_14047ABE0* pCallback)
{
    if (sub_0000000140BA7B60((char*)sub_0000000140B8B7B0() + 0x545490, 1))
    {
        if (!g_0000000141C79063)
        {
            g_0000000141C79063 = true;
            g_0000000141C813CA = false;
            Argument_14047ABE0 tArgument(5, sub_000000014047A310);
            sub_0000000140BA8100((Signal_140120330*)((char*)sub_0000000140B8B7B0() + 0x545490), (Argument_140120330*)&tArgument);
            (Callback_14047ABE0&)g_00000001419034E8 = *pCallback;
        }
    }
    else
    {
        g_0000000141C813CA = true;
        g_0000000141C813CB = true;
        g_0000000141C79063 = false;
        g_0000000141C813C9 = false;
    }
}
