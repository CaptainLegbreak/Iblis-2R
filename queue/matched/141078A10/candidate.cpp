// 0x0000000141078A10  fire the pending one-shot callback (with the id and the value, 0xBBD standing in for 0),
// then record the value and notify
using U64 = unsigned long long;
union Tagged14005F1C0 { unsigned char bHeap : 1; U64 nValue; };
void sub_000000014005EF70(Tagged14005F1C0*);   // 0x000000014005EF70

struct Target_141078A10
{
    virtual void Destroy(int);
    virtual void Call(int&& nId, int&& nValue);
};

struct Callback_141078A10
{
    U64 nWord;
    char aStorage[0x20];

    Callback_141078A10() : nWord(1) {}
    void operator()(int nId, int nValue) { Target()->Call(static_cast<int&&>(nId), static_cast<int&&>(nValue)); }
    Target_141078A10* Target() { return (*reinterpret_cast<const unsigned char*>(this) & 1) ? reinterpret_cast<Target_141078A10*>(nWord & ~1ull) : reinterpret_cast<Target_141078A10*>(this); }
    void Reset()
    {
        if (Target_141078A10* pTarget = Target())
        {
            pTarget->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    ~Callback_141078A10() { Reset(); }
};
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

struct Owner_141078A10
{
    char pad000[0xF0];
    char tTable[0x68];                      // 0xF0
    Callback_141078A10 tPending;            // 0x158
};
struct Event_141078B30
{
    void Broadcast(int nA, int nB);   // 0x0000000141078B30
};
void sub_00000001410A9110(int nId);   // 0x00000001410A9110

// 0x0000000141078A10
void sub_0000000141078A10(Owner_141078A10* pOwner, int nId, int* pValue)
{
    if (pOwner->tPending.Target())
    {
        Callback_141078A10 tCallback;
        sub_000000014007FF80(&tCallback.nWord, &pOwner->tPending.nWord);
        pOwner->tPending.Reset();
        int nValue = *pValue;
        if (!nValue)
            nValue = 0xBBD;
        tCallback(nId, nValue);
    }
    ((Event_141078B30*)(pOwner->tTable))->Broadcast(nId, *pValue);
    sub_00000001410A9110(nId);
}
