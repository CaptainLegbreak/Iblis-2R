union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
void sub_00000001400781C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400781C0
// iblis: differs this unit's own view of the types; same registers and sizes

// The object a callable holds, inline or on the heap: slot 0 destroys it, slot 1 calls it.
struct Held_141379FB0
{
    virtual void Destroy(unsigned int nFlags);
    virtual void Invoke();
};

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_141379FB0
{
    alignas(8) char abStorage[0x28];

    unsigned long long& Word() { return *(unsigned long long*)abStorage; }
    Held_141379FB0* Target()
    { return [&]() -> Held_141379FB0* {
        return ((Tagged14005F1C0*)abStorage)->bHeap ? (Held_141379FB0*)(Word() & ~1ull) : (Held_141379FB0*)abStorage;
    }(); }
    bool Empty()
    {
        return (Word() & 1) && !(Word() & ~1ull);
    }
    void Destroy()
    {
        Held_141379FB0* pHeld = Target();
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)abStorage);
        }
    }
};

struct Poster_141379FB0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Post(unsigned long long nMessageId, void* pData);
};

struct Game_141379FB0
{
    char pad00[0x210];
    Poster_141379FB0 tPoster;               // 0x210
};

// A message id passed packed in one register: the low half is its type, the high half its number.
inline unsigned long long MakeMessageId_141379FB0(unsigned int nType, unsigned int nId)
{
    return (unsigned long long)nId << 32 | nType;
}

struct Owner_141379FB0
{
    char pad00[8];
    Game_141379FB0* pGame;                  // 0x08
    char pad10[0x38 - 0x10];
    Function_141379FB0 tCallback;           // 0x38

    void sub_0000000141379FB0(void** ppData);
};

// Takes the pending callback (clearing it) and calls it; with none, posts message 1/6 instead.
// 0x0000000141379FB0
void Owner_141379FB0::sub_0000000141379FB0(void** ppData)
{
    Function_141379FB0 tPending;
    tPending.Word() = 1;
    sub_00000001400781C0(&tPending.Word(), &tCallback.Word());
    tCallback.Destroy();
    if (!tPending.Target())
        pGame->tPoster.Post(MakeMessageId_141379FB0(1, 6), *ppData);
    else
        tPending.Target()->Invoke();
    tPending.Destroy();
}
