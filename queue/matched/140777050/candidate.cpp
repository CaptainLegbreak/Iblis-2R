struct D2UnkInterface1407E8170
{
    virtual void Virtual0() = 0;
    virtual void Virtual1() = 0;
    virtual bool Virtual2() = 0;
};

// 0x0000000140777050
bool sub_0000000140777050(D2UnkInterface1407E8170* pThis)
{
    return !pThis->Virtual2();
}
