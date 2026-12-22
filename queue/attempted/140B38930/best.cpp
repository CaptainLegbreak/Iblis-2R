// Read-file request: handles the result of a read step. Failures that need another pass set the next state and
// queue the step function again; a final result is stored (0 with no data error 0xE when the request must have data),
// the request is marked done and its completion callback runs.
struct Callback_B2CA70{void*value;void(*function)(void*,void*,const char*);void*context;};
void sub_0000000140B2CA70(Callback_B2CA70* p, const char* text, void*, float ratio);   // 0x0000000140B2CA70

struct Request_140B38930;
void sub_0000000140B37A70(Request_140B38930* p);   // 0x0000000140B37A70
void sub_0000000140B37530(Request_140B38930* p);   // 0x0000000140B37530
unsigned char sub_0000000140B39D20(Request_140B38930* p);   // 0x0000000140B39D20

struct Queue_140B38930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Post(void (*pfn)(Request_140B38930*), Request_140B38930* p);
};

struct Owner_140B38930
{
    char unk0x00[0x2A8];
    Callback_B2CA70 tProgress;              // 0x2A8
    char unk0x2C0[0xA00 - 0x2C0];
    Queue_140B38930* pQueue;                // 0xA00
};

struct Request_140B38930
{
    char unk0x00[0x10];
    Owner_140B38930* pOwner;                // 0x10
    void* pUser;                            // 0x18
    void (*pfnDone)(void* pContext, Owner_140B38930* pOwner, void* pUser);   // 0x20
    void* pContext;                         // 0x28
    unsigned char nResult;                  // 0x30
    unsigned char b31;                      // 0x31
    char unk0x32[0x1E];
    unsigned char nState;                   // 0x50
    char unk0x51[0x47];
    void* pInline;                          // 0x98
    bool bNeedData;                         // 0xA0
    char unk0xA1[0xB];
    unsigned char nKind;                    // 0xAC
    char unk0xAD[0xB];
    int nMode;                              // 0xB8
    char unk0xBC[4];
    unsigned long long nC0;                 // 0xC0
    char unk0xC8[8];
    void* pData;                            // 0xD0
    void* pRepair;                          // 0xD8

    void SetResult(unsigned char n)
    {
        if (bNeedData && !n)
            n = 0xE;
        nResult = n;
    }
    void Finish()
    {
        nState = 0x10;
        b31 = 0;
        if (pfnDone)
            pfnDone(pContext, pOwner, pUser);
    }
    void Retry()
    {
        if (nMode == 1)
            sub_0000000140B37530(this);
        nState = 9;
    }
};

// 0x0000000140B38930
void sub_0000000140B38930(Request_140B38930* p, unsigned char nError)
{
    p->nC0 = 0;
    switch (nError)
    {
    case 0:
        goto check;
    case 6:
        goto stop;
    case 7:
        goto missing;
    case 8:
        goto repair;
    }
    p->SetResult(nError);
    goto done;
repair:
    sub_0000000140B2CA70(&p->pOwner->tProgress, "read_file.repair.start", nullptr, 1.0f);
    if (!p->pRepair)
        goto retry;
    p->nState = 8;
    goto post;
missing:
    if (!p->pRepair)
        goto retry;
    p->nState = 6;
    goto post;
retry:
    p->Retry();
    goto post;
stop:
    p->nState = 0xA;
post:
    p->pOwner->pQueue->Post(sub_0000000140B37A70, p);
    return;
check:
    if (p->pData != p->pInline)
    {
        p->nState = 0xF;
        if (p->nKind != 3)
            goto post;
        p->SetResult(sub_0000000140B39D20(p));
    }
    else
        p->SetResult(0);
done:
    p->Finish();
}
