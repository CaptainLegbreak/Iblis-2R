struct Event_1409AE740
{
    char _unk0x00[0x58];
    int nType;   // +0x58
};

struct Context_1409AE740
{
    void* _unk0x00[0xA0 / 8];
};

void Resources_1409EBF00(Context_1409AE740* pContext);   // 0x00000001409EBF00
struct Resources_1409EC000
{
    void sub_00000001409EC000();   // 0x00000001409EC000
};

struct Result_1409EA050
{
    void* pValue;
};

struct Handler_1409AE740
{
    Result_1409EA050 sub_00000001409EA050(Event_1409AE740* pEvent, void* pArg, Context_1409AE740* pContext);   // 0x00000001409EA050
};

// Handles event type 0x148: builds a context, passes the event to the handler, then tears the context down.
// 0x00000001409AE740
void sub_00000001409AE740(Handler_1409AE740* pThis, Event_1409AE740* pEvent, void* pArg)
{
    if (pEvent->nType == 0x148)
    {
        Context_1409AE740 tContext;
        Resources_1409EBF00(&tContext);
        pThis->sub_00000001409EA050(pEvent, pArg, &tContext);
        ((Resources_1409EC000*)(&tContext))->sub_00000001409EC000();
    }
}
