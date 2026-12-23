struct D2Owned14144A900Strc
{
    virtual void Virtual00();
    virtual ~D2Owned14144A900Strc();
};

// 0x000000014144A900
void sub_000000014144A900(D2Owned14144A900Strc** ppOwned)
{
    delete *ppOwned;
}
