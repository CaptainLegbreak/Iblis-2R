// 0x00000001410FCEB0  fire the pending one-shot callback (with the id and the value, 0xBBD standing in for 0),
// then record the value and notify
using U64 = unsigned long long;
union Tagged14005F1C0 { unsigned char bHeap : 1; U64 nValue; };
void sub_000000014005F1C0(Tagged14005F1C0*);   // 0x000000014005F1C0

struct Target_1410FCEB0
{
    virtual void Destroy(int);
    virtual void Call(int&& nId, int&& nValue);
};

struct Callback_1410FCEB0
{
    U64 nWord;
    char aStorage[0x20];

    Callback_1410FCEB0() : nWord(1) {}
    void operator()(int nId, int nValue) { Target()->Call(static_cast<int&&>(nId), static_cast<int&&>(nValue)); }
    Target_1410FCEB0* Target() { return (*reinterpret_cast<const unsigned char*>(this) & 1) ? reinterpret_cast<Target_1410FCEB0*>(nWord & ~1ull) : reinterpret_cast<Target_1410FCEB0*>(this); }
    void Reset()
    {
        if (Target_1410FCEB0* pTarget = Target())
        {
            pTarget->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    ~Callback_1410FCEB0() { Reset(); }
};
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

struct Owner_1410FCEB0
{
    char pad000[0xF0];
    char tTable[0x68];                      // 0xF0
    Callback_1410FCEB0 tPending;            // 0x158
};
struct Event_1410FCFD0
{
    void Broadcast(int nA, int nB);   // 0x00000001410FCFD0
};
void sub_000000014112D840(int nId);   // 0x000000014112D840

// 0x00000001410FCEB0
void sub_00000001410FCEB0(Owner_1410FCEB0* pOwner, int nId, int* pValue)
{
    if (pOwner->tPending.Target())
    {
        Callback_1410FCEB0 tCallback;
        sub_000000014008F8C0(&tCallback.nWord, &pOwner->tPending.nWord);
        pOwner->tPending.Reset();
        int nValue = *pValue;
        if (!nValue)
            nValue = 0xBBD;
        tCallback(nId, nValue);
    }
    ((Event_1410FCFD0*)(pOwner->tTable))->Broadcast(nId, *pValue);
    sub_000000014112D840(nId);
}
