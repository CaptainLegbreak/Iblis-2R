// iblis: std:c++17
struct Target_0000000141074000;

struct Channel_0000000141074000
{
    virtual Target_0000000141074000* GetTarget();
};

struct Service_1411B60C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual Channel_0000000141074000* FindChannel(int nId);   // 0x10
};

struct EventSinkHolder
{
    Service_1411B60C0* pSink;
};
extern EventSinkHolder g_0000000141DCD1E8;   // 0x0000000141DCD1E8

struct Key_0000000141074000
{
    unsigned long long nValue;
};
void sub_00000001410C95E0(Target_0000000141074000* pTarget, const Key_0000000141074000* pKey);   // 0x00000001410C95E0
// iblis: differs the same object under the type this unit uses

struct Array_14106FEC0;
void sub_000000014106FEC0(Array_14106FEC0* pArray);   // 0x000000014106FEC0

struct Account_0000000141074000
{
    char aUnk0[8];
    int nChannelId;                         // 0x08
};
struct Session_0000000141074000
{
    char aUnk000[0x148];
    Account_0000000141074000* pAccount;     // 0x148
};
struct Context_0000000141074000
{
    char aUnk00[0xB8];
    Session_0000000141074000* pSession;     // 0xB8
};

struct Object_0000000141074000
{
    void* pVtbl;                            // 0x00
    Context_0000000141074000* pContext;     // 0x08
    char aUnk010[0x1A8 - 0x10];
    char tPending[8];                       // 0x1A8

    void Notify(unsigned long long nKey)
    {
        int nChannelId = pContext->pSession->pAccount->nChannelId;
        Channel_0000000141074000* pChannel = g_0000000141DCD1E8.pSink->FindChannel(nChannelId);
        if (pChannel)
        {
            Target_0000000141074000* pTarget = pChannel->GetTarget();
            if (pTarget)
            {
                Key_0000000141074000 tKey = { nKey };
                sub_00000001410C95E0(pTarget, &tKey);
            }
        }
    }
};

// Sends the two shutdown notices to the account's channel target, then clears the pending list.
// 0x0000000141074000
void sub_0000000141074000(Object_0000000141074000* pThis)
{
    pThis->Notify(0xb5dd8a75c0000001ull);
    pThis->Notify(0xb5dd8a75c0000002ull);
    sub_000000014106FEC0(reinterpret_cast<Array_14106FEC0*>(pThis->tPending));
}
