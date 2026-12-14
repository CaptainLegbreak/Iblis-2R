struct Key_140FBF840
{
    void* p0;         // 0x00
    void* p8;         // 0x08
};

struct Event_140FBF840
{
    Key_140FBF840 key; // 0x00
    int nType;         // 0x10
};

struct Handler_140FBF840;

typedef bool (*HandlerFn_140FBF840)(Handler_140FBF840* pThis, void* pContext, Key_140FBF840* pKey, int nArg, int nExtra);

struct Handler_140FBF840
{
    HandlerFn_140FBF840* pVtbl;
};

struct Owner_140FBF840
{
    char pad0[0x18];
    Handler_140FBF840* pHandler;   // 0x18
};

bool sub_0000000140FC55C0(Owner_140FBF840* pThis);   // 0x0000000140FC55C0

// 0x0000000140FBF840
bool sub_0000000140FBF840(Owner_140FBF840* pThis, Event_140FBF840* pEvent, void* pContext, int nArg, int nExtra)
{
    if (!sub_0000000140FC55C0(pThis))
        return false;
    Handler_140FBF840* pHandler = pThis->pHandler;
    if (!pHandler)
        return false;
    int nType = pEvent->nType;
    HandlerFn_140FBF840 pfn;
    if (nType != 0x1F)
    {
        if (nType != 0x22)
            return false;
        pfn = pHandler->pVtbl[3];
    }
    else
        pfn = pHandler->pVtbl[2];
    Key_140FBF840 key = pEvent->key;
    return pfn(pHandler, pContext, &key, nArg, nExtra);
}
