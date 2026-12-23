// iblis: std:c++17
struct Pair_140FBF840
{
    void* p0;
    void* p8;
};
struct Key_140FBF840
{
    Pair_140FBF840 tPair;                   // 0x00
    Key_140FBF840(const Key_140FBF840& tOther) : tPair(tOther.tPair) {}
};

struct Event_140FBF840
{
    Key_140FBF840 tKey;                     // 0x00
    int nType;                              // 0x10
};

struct Context_140FBF840;
struct Handler_140FBF840
{
    virtual void Slot0();
    virtual void Slot1();
    virtual bool OnFirst(Context_140FBF840* pContext, Key_140FBF840 tKey, int nArg, int nExtra);    // slot 2
    virtual bool OnSecond(Context_140FBF840* pContext, Key_140FBF840 tKey, int nArg, int nExtra);   // slot 3
};

struct Owner_140FBF840
{
    char pad00[0x18];
    Handler_140FBF840* pHandler;            // 0x18
};

bool sub_0000000140FC55C0(Owner_140FBF840* pThis);   // 0x0000000140FC55C0

// Hands the event to the owner's handler when it is of one of the two kinds the handler takes.
// 0x0000000140FBF840
bool sub_0000000140FBF840(Owner_140FBF840* pThis, Event_140FBF840* pEvent, Context_140FBF840* pContext, int nArg, int nExtra)
{
    if (!sub_0000000140FC55C0(pThis))
        return false;
    Handler_140FBF840* pHandler = pThis->pHandler;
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
