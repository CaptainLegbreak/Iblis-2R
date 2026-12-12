struct D2UnkInterface1407E8170
{
    virtual void Virtual0() = 0;
    virtual void Virtual1() = 0;
    virtual bool Virtual2() = 0;
};

// 0x00000001407E8170
bool sub_00000001407E8170(D2UnkInterface1407E8170* pThis)
{
    return !pThis->Virtual2();
}
