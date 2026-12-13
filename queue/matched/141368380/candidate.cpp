struct D2Handler141368380Strc
{
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08(void* pContext, int nValue, int nCount);
};

struct D2Owner141368380Strc
{
    char pad0x00[0x48];
    D2Handler141368380Strc tHandler;    // 0x48
};

struct D2Object141368380Strc
{
    void* p0;                           // 0x00
    D2Owner141368380Strc* pOwner;       // 0x08
    void* pContext;                     // 0x10
};

struct D2Event141368380Strc
{
    int n0;                             // 0x00
    int nValue;                         // 0x04
};

struct D2Info141368380Strc
{
    char pad0x00[0x38];
    int nCount;                         // 0x38
};

// 0x0000000141368380
void sub_0000000141368380(D2Object141368380Strc* pObject, D2Event141368380Strc* pEvent, D2Info141368380Strc* pInfo)
{
    pObject->pOwner->tHandler.Virtual08(pObject->pContext, pEvent->nValue, pInfo->nCount);
}
