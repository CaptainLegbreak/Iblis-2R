struct D2Owned14144A900Strc
{
    virtual void Virtual00();
    virtual ~D2Owned14144A900Strc();
};

// 0x00000001413BC2C0
void sub_00000001413BC2C0(D2Owned14144A900Strc** ppOwned)
{
    delete *ppOwned;
}
