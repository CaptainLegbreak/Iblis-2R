// iblis: std:c++17
struct Pair_140F3B570
{
    void* p0;
    void* p8;
};
struct Key_140F3B570
{
    Pair_140F3B570 tPair;                   // 0x00
    Key_140F3B570(const Key_140F3B570& tOther) : tPair(tOther.tPair) {}
};

struct Event_140F3B570
{
    Key_140F3B570 tKey;                     // 0x00
    int nType;                              // 0x10
};

struct Context_140F3B570;
struct Handler_140F3B570
{
    virtual void Slot0();
    virtual void Slot1();
    virtual bool OnFirst(Context_140F3B570* pContext, Key_140F3B570 tKey, int nArg, int nExtra);    // slot 2
    virtual bool OnSecond(Context_140F3B570* pContext, Key_140F3B570 tKey, int nArg, int nExtra);   // slot 3
};

struct Owner_140F3B570
{
    char pad00[0x18];
    Handler_140F3B570* pHandler;            // 0x18
};

bool sub_0000000140F412F0(Owner_140F3B570* pThis);   // 0x0000000140F412F0

// Hands the event to the owner's handler when it is of one of the two kinds the handler takes.
// 0x0000000140F3B570
bool sub_0000000140F3B570(Owner_140F3B570* pThis, Event_140F3B570* pEvent, Context_140F3B570* pContext, int nArg, int nExtra)
{
    if (!sub_0000000140F412F0(pThis))
        return false;
    Handler_140F3B570* pHandler = pThis->pHandler;
    if (!pHandler)
        return false;
    switch (pEvent->nType)
    {
    case 0x1F:
        return pHandler->OnFirst(pContext, pEvent->tKey, nArg, nExtra);
    case 0x22:
        return pHandler->OnSecond(pContext, pEvent->tKey, nArg, nExtra);
    }
    return false;
}
