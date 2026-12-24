struct D2Target14145ABB0Strc
{
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
};

struct D2Object14145ABB0Strc
{
    char pad0x00[0xD0];
    D2Target14145ABB0Strc* pTarget;     // 0xD0
};

// 0x000000014145ABB0
void sub_000000014145ABB0(D2Object14145ABB0Strc* pObject)
{
    if (pObject->pTarget)
    {
        pObject->pTarget->Virtual04();
    }
}
