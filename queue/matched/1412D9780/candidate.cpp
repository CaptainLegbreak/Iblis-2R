struct D2Handler1412D9780Strc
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

struct D2Owner1412D9780Strc
{
    char pad0x00[0x48];
    D2Handler1412D9780Strc tHandler;    // 0x48
};

struct D2Object1412D9780Strc
{
    void* p0;                           // 0x00
    D2Owner1412D9780Strc* pOwner;       // 0x08
    void* pContext;                     // 0x10
};

struct D2Event1412D9780Strc
{
    int n0;                             // 0x00
    int nValue;                         // 0x04
};

struct D2Info1412D9780Strc
{
    char pad0x00[0x38];
    int nCount;                         // 0x38
};

// 0x00000001412D9780
void sub_00000001412D9780(D2Object1412D9780Strc* pObject, D2Event1412D9780Strc* pEvent, D2Info1412D9780Strc* pInfo)
{
    pObject->pOwner->tHandler.Virtual08(pObject->pContext, pEvent->nValue, pInfo->nCount);
}
