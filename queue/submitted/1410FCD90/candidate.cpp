union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

struct Handler_1410FCD90
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(int&& nA, int&& nB);    // 0x08
};

// A callable (blz::function<void(int, int)>): the target inline, or a heap pointer with the low bit set.
struct Function_1410FCD90
{
    unsigned long long nTag;                // 0x00
    unsigned long long aStorage[4];         // 0x08

    Handler_1410FCD90* Get()
    {
        return (*(const unsigned char*)&nTag & 1) ? (Handler_1410FCD90*)(nTag & ~1ull) : (Handler_1410FCD90*)this;
    }
    Function_1410FCD90(Function_1410FCD90&& tOther)
    {
        nTag = 1;
        sub_000000014008F8C0(&nTag, &tOther.nTag);
    }
    void Reset()
    {
        if (Handler_1410FCD90* p = Get())
        {
            p->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
    ~Function_1410FCD90() { Reset(); }
    void operator()(int nA, int nB)
    {
        Get()->Invoke(static_cast<int&&>(nA), static_cast<int&&>(nB));
    }
};

struct Event_1410FD220
{
    void Broadcast(int nA);   // 0x00000001410FD220
};

struct Notifier_1410FCD90
{
    char pad000[0x50];
    Event_1410FD220 tEvent;                 // 0x50
    char pad051[0x158 - 0x51];
    Function_1410FCD90 tOnce;               // 0x158

    void sub_00000001410FCD90(int nValue);
};

// Fires the one-shot callback (taken out first, so it runs once) with the value, then tells the listeners.
// 0x00000001410FCD90
void Notifier_1410FCD90::sub_00000001410FCD90(int nValue)
{
    if (tOnce.Get())
    {
        Function_1410FCD90 tCallback(static_cast<Function_1410FCD90&&>(tOnce));
        tOnce.Reset();
        tCallback(nValue, 0);
    }
    tEvent.Broadcast(nValue);
}
