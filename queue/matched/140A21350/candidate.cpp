struct Event_140A21350
{
    char _unk0x00[0x58];
    int nType;   // +0x58
};

struct Context_140A21350
{
    void* _unk0x00[0xA0 / 8];
};

void Resources_140A5EC40(Context_140A21350* pContext);   // 0x0000000140A5EC40
struct Resources_140A5ED40
{
    void sub_0000000140A5ED40();   // 0x0000000140A5ED40
};

struct Result_140A5CD40
{
    void* pValue;
};

struct Handler_140A21350
{
    Result_140A5CD40 sub_0000000140A5CD40(Event_140A21350* pEvent, void* pArg, Context_140A21350* pContext);   // 0x0000000140A5CD40
};

// Handles event type 0x148: builds a context, passes the event to the handler, then tears the context down.
// 0x0000000140A21350
void sub_0000000140A21350(Handler_140A21350* pThis, Event_140A21350* pEvent, void* pArg)
{
    if (pEvent->nType == 0x148)
    {
        Context_140A21350 tContext;
        Resources_140A5EC40(&tContext);
        pThis->sub_0000000140A5CD40(pEvent, pArg, &tContext);
        ((Resources_140A5ED40*)(&tContext))->sub_0000000140A5ED40();
    }
}
