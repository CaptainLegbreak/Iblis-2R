union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

struct Handler_1410788F0
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(int&& nA, int&& nB);    // 0x08
};

// A callable (blz::function<void(int, int)>): the target inline, or a heap pointer with the low bit set.
struct Function_1410788F0
{
    unsigned long long nTag;                // 0x00
    unsigned long long aStorage[4];         // 0x08

    Handler_1410788F0* Get()
    {
        return (*(const unsigned char*)&nTag & 1) ? (Handler_1410788F0*)(nTag & ~1ull) : (Handler_1410788F0*)this;
    }
    Function_1410788F0(Function_1410788F0&& tOther)
    {
        nTag = 1;
        sub_000000014007FF80(&nTag, &tOther.nTag);
    }
    void Reset()
    {
        if (Handler_1410788F0* p = Get())
        {
            p->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
    ~Function_1410788F0() { Reset(); }
    void operator()(int nA, int nB)
    {
        Get()->Invoke(static_cast<int&&>(nA), static_cast<int&&>(nB));
    }
};

struct Event_141078D80
{
    void Broadcast(int nA);   // 0x0000000141078D80
};

struct Notifier_1410788F0
{
    char pad000[0x50];
    Event_141078D80 tEvent;                 // 0x50
    char pad051[0x158 - 0x51];
    Function_1410788F0 tOnce;               // 0x158

    void sub_00000001410788F0(int nValue);
};

// Fires the one-shot callback (taken out first, so it runs once) with the value, then tells the listeners.
// 0x00000001410788F0
void Notifier_1410788F0::sub_00000001410788F0(int nValue)
{
    if (tOnce.Get())
    {
        Function_1410788F0 tCallback(static_cast<Function_1410788F0&&>(tOnce));
        tOnce.Reset();
        tCallback(nValue, 0);
    }
    tEvent.Broadcast(nValue);
}
