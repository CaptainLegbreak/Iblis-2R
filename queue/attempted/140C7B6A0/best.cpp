struct Manager;
Manager* sub_0000000140C062C0();   // 0x0000000140C062C0

struct Obj_140C7B720
{
    char pad[8];
    int nState;                             // 0x08
    char pad0C[0x18 - 0x0C];
    int nMode;                              // 0x18
    void* pPending;                         // 0x20
};

void sub_0000000140C7B740(Obj_140C7B720* p); // 0x0000000140C7B740

class Listener_140C7B6A0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void Remove(long long nId);    // +0x28
};

struct Subscription_140C7B6A0
{
    Listener_140C7B6A0* pListener;          // +0x00 (manager +0x557320)
    char pad08[0x30 - 0x08];
    long long nId;                          // +0x30
    char bActive;                          // +0x38
};

// 0x0000000140C7B6A0
void sub_0000000140C7B6A0(Obj_140C7B720* p, void* pTarget)
{
    if (!pTarget)
    {
        Subscription_140C7B6A0* pSubscription =
            (Subscription_140C7B6A0*)((char*)sub_0000000140C062C0() + 0x557320);
        if (pSubscription->bActive != 0)
            pSubscription->pListener->Remove(pSubscription->nId);
        if (pSubscription->bActive != 0)
            pSubscription->bActive = 0;
        p->nMode = 3;
        p->pPending = nullptr;
    }
    else
        sub_0000000140C7B740(p);
    p->nState = 2;
}
