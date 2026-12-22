// iblis: std:c++17
struct Target_00000001410F83A0;

struct Channel_00000001410F83A0
{
    virtual Target_00000001410F83A0* GetTarget();
};

struct Service_14123A930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual Channel_00000001410F83A0* FindChannel(int nId);   // 0x10
};

struct EventSinkHolder
{
    Service_14123A930* pSink;
};
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8

struct Key_00000001410F83A0
{
    unsigned long long nValue;
};
void sub_000000014114DC20(Target_00000001410F83A0* pTarget, const Key_00000001410F83A0* pKey);   // 0x000000014114DC20
// iblis: differs the same object under the type this unit uses

struct Array_1410F41A0;
void sub_00000001410F41A0(Array_1410F41A0* pArray);   // 0x00000001410F41A0

struct Account_00000001410F83A0
{
    char aUnk0[8];
    int nChannelId;                         // 0x08
};
struct Session_00000001410F83A0
{
    char aUnk000[0x148];
    Account_00000001410F83A0* pAccount;     // 0x148
};
struct Context_00000001410F83A0
{
    char aUnk00[0xB8];
    Session_00000001410F83A0* pSession;     // 0xB8
};

struct Object_00000001410F83A0
{
    void* pVtbl;                            // 0x00
    Context_00000001410F83A0* pContext;     // 0x08
    char aUnk010[0x1A8 - 0x10];
    char tPending[8];                       // 0x1A8

    void Notify(unsigned long long nKey)
    {
        int nChannelId = pContext->pSession->pAccount->nChannelId;
        Channel_00000001410F83A0* pChannel = g_0000000141EBC5B8.pSink->FindChannel(nChannelId);
        if (pChannel)
        {
            Target_00000001410F83A0* pTarget = pChannel->GetTarget();
            if (pTarget)
            {
                Key_00000001410F83A0 tKey = { nKey };
                sub_000000014114DC20(pTarget, &tKey);
            }
        }
    }
};

// Sends the two shutdown notices to the account's channel target, then clears the pending list.
// 0x00000001410F83A0
void sub_00000001410F83A0(Object_00000001410F83A0* pThis)
{
    pThis->Notify(0xb5dd8a75c0000001ull);
    pThis->Notify(0xb5dd8a75c0000002ull);
    sub_00000001410F41A0(reinterpret_cast<Array_1410F41A0*>(pThis->tPending));
}
