union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
void sub_000000014006E5A0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014006E5A0
// iblis: differs this unit's own view of the types; same registers and sizes

// The object a callable holds, inline or on the heap: slot 0 destroys it, slot 1 calls it.
struct Held_1412EB750
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Invoke();
};

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_1412EB750
{
    alignas(8) char abStorage[0x28];

    unsigned long long& Word() { return *(unsigned long long*)abStorage; }
    Held_1412EB750* Target()
    { return [&]() -> Held_1412EB750* {
        return ((Tagged14005F1C0*)abStorage)->bHeap ? (Held_1412EB750*)(Word() & ~1ull) : (Held_1412EB750*)abStorage;
    }(); }
    bool Empty()
    {
        return (Word() & 1) && !(Word() & ~1ull);
    }
    void Destroy()
    {
        Held_1412EB750* pHeld = Target();
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)abStorage);
        }
    }
};

struct Poster_1412EB750
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Post(unsigned long long nMessageId, void* pData);
};

struct Game_1412EB750
{
    char pad00[0x210];
    Poster_1412EB750 tPoster;               // 0x210
};

// A message id passed packed in one register: the low half is its type, the high half its number.
inline unsigned long long MakeMessageId_1412EB750(unsigned int nType, unsigned int nId)
{
    return (unsigned long long)nId << 32 | nType;
}

struct Owner_1412EB750
{
    char pad00[8];
    Game_1412EB750* pGame;                  // 0x08
    char pad10[0x38 - 0x10];
    Function_1412EB750 tCallback;           // 0x38

    void sub_00000001412EB750(void** ppData);
};

// Takes the pending callback (clearing it) and calls it; with none, posts message 1/6 instead.
// 0x00000001412EB750
void Owner_1412EB750::sub_00000001412EB750(void** ppData)
{
    Function_1412EB750 tPending;
    tPending.Word() = 1;
    sub_000000014006E5A0(&tPending.Word(), &tCallback.Word());
    tCallback.Destroy();
    if (!tPending.Target())
        pGame->tPoster.Post(MakeMessageId_1412EB750(1, 6), *ppData);
    else
        tPending.Target()->Invoke();
    tPending.Destroy();
}
