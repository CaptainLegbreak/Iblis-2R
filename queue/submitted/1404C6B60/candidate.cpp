// iblis: std:c++17
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
bool sub_0000000140C22830(void* pThis, int nState);   // 0x0000000140C22830
// iblis: differs the caller hands over the state it asks about, which the function doesn't read

struct Account_1404C6290;
void sub_00000001404C6290(Account_1404C6290* pAccount);   // 0x00000001404C6290

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct TaggedSlot14008DC40 { unsigned long long nValue; };
void sub_000000014008DC40(TaggedSlot14008DC40* pSlot);   // 0x000000014008DC40
struct Storage_1400781C0 { unsigned long long aWords[5]; };
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

struct Target_1404C6B60 { virtual void Destroy(unsigned int nFlags); };
extern void* g_000000014171A268[];   // 0x000000014171A268
extern const char g_0000000141718CA8[];   // 0x0000000141718CA8

// A small-buffer callable: bit 0 of its first word marks a heap object.
struct Callback_1404C6B60
{
    unsigned long long nValue;              // 0x00
    char aInline[0x20];                     // 0x08

    Callback_1404C6B60(void (*pfn)(Account_1404C6290*))
    {
        *(void**)aInline = (void*)pfn;
        nValue = (unsigned long long)g_000000014171A268;
    }
    ~Callback_1404C6B60() { sub_000000014008DC40((TaggedSlot14008DC40*)this); }

    Target_1404C6B60* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (Target_1404C6B60*)(nValue & ~1ull) : (Target_1404C6B60*)this;
    }
    Callback_1404C6B60& operator=(const Callback_1404C6B60& tOther)
    {
        if (&tOther != this)
        {
            Target_1404C6B60* pTarget = Get();
            if (pTarget)
            {
                pTarget->Destroy(0);
                sub_000000014005F1C0((Tagged14005F1C0*)this);
            }
            sub_00000001400781C0((Storage_1400781C0*)this, (Storage_1400781C0*)&tOther);
        }
        return *this;
    }
};
extern Tagged14005F1C0 g_00000001419F2558;   // 0x00000001419F2558

struct Argument_1404C6B60
{
    const void* pVtbl;                      // 0x00
    unsigned int nType;                     // 0x08
    unsigned long long nMask;               // 0x10
    Callback_1404C6B60 tCallback;           // 0x18

    Argument_1404C6B60(unsigned int n, void (*pfn)(Account_1404C6290*)) : nType(n), nMask(0x7FFFFFFFFFFFFFFFull), tCallback(pfn) { pVtbl = g_0000000141718CA8; }
    ~Argument_1404C6B60() { pVtbl = g_0000000141718CA8; }
};
struct Signal_140145E20;
struct Argument_140145E20;
void sub_0000000140C22DD0(Signal_140145E20* pSignal, Argument_140145E20* pArgument);   // 0x0000000140C22DD0

extern bool g_0000000141D705D5;   // 0x0000000141D705D5
extern bool g_0000000141D705D6;   // 0x0000000141D705D6
extern bool g_0000000141D705D7;   // 0x0000000141D705D7
extern bool g_0000000141D70683;   // 0x0000000141D70683

// Asks the account service once and keeps the callback for the answer; without a connection the flags are reset.
// 0x00000001404C6B60
void sub_00000001404C6B60(Callback_1404C6B60* pCallback)
{
    if (sub_0000000140C22830((char*)sub_0000000140C062C0() + 0x545490, 1))
    {
        if (!g_0000000141D70683)
        {
            g_0000000141D70683 = true;
            g_0000000141D705D6 = false;
            Argument_1404C6B60 tArgument(5, sub_00000001404C6290);
            sub_0000000140C22DD0((Signal_140145E20*)((char*)sub_0000000140C062C0() + 0x545490), (Argument_140145E20*)&tArgument);
            (Callback_1404C6B60&)g_00000001419F2558 = *pCallback;
        }
    }
    else
    {
        g_0000000141D705D6 = true;
        g_0000000141D705D7 = true;
        g_0000000141D70683 = false;
        g_0000000141D705D5 = false;
    }
}
