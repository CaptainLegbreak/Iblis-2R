// iblis: std:c++17
struct Target_000000014109EEA0;

struct Channel_000000014109EEA0
{
    virtual Target_000000014109EEA0* GetTarget();
};

struct Service_1411B60C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual Channel_000000014109EEA0* FindChannel(int nId);   // 0x10
};

struct EventSinkHolder
{
    Service_1411B60C0* pSink;
};
extern EventSinkHolder g_0000000141DCD1E8;   // 0x0000000141DCD1E8

struct Key_000000014109EEA0
{
    unsigned long long nValue;
};
void sub_00000001410C95E0(Target_000000014109EEA0* pTarget, const Key_000000014109EEA0* pKey);   // 0x00000001410C95E0
// iblis: differs the same object under the type this unit uses

struct Array_14106FEC0;
void sub_000000014106FEC0(Array_14106FEC0* pArray);   // 0x000000014106FEC0

struct Account_000000014109EEA0
{
    char aUnk0[8];
    int nChannelId;                         // 0x08
};
struct Session_000000014109EEA0
{
    char aUnk000[0x148];
    Account_000000014109EEA0* pAccount;     // 0x148
};
struct Context_000000014109EEA0
{
    char aUnk00[0xB8];
    Session_000000014109EEA0* pSession;     // 0xB8
};

struct Object_000000014109EEA0
{
    void* pVtbl;                            // 0x00
    Context_000000014109EEA0* pContext;     // 0x08
    char aUnk010[0x440 - 0x10];
    char tPending[8];                       // 0x440

    void Notify(unsigned long long nKey)
    {
        int nChannelId = pContext->pSession->pAccount->nChannelId;
        Channel_000000014109EEA0* pChannel = g_0000000141DCD1E8.pSink->FindChannel(nChannelId);
        if (pChannel)
        {
            Target_000000014109EEA0* pTarget = pChannel->GetTarget();
            if (pTarget)
            {
                Key_000000014109EEA0 tKey = { nKey };
                sub_00000001410C95E0(pTarget, &tKey);
            }
        }
    }
};

// Sends the two shutdown notices to the account's channel target, then clears the pending list.
// 0x000000014109EEA0
void sub_000000014109EEA0(Object_000000014109EEA0* pThis)
{
    pThis->Notify(0xC20832AFC0000001ull);
    pThis->Notify(0xC20832AFC0000002ull);
    sub_000000014106FEC0(reinterpret_cast<Array_14106FEC0*>(pThis->tPending));
}
