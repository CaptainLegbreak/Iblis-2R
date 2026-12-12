struct D2Owned14088AB30Strc
{
    virtual void Virtual00();
    virtual void Virtual01();
    virtual ~D2Owned14088AB30Strc();
};

// 0x000000014088AB30
void sub_000000014088AB30(D2Owned14088AB30Strc** ppOwned)
{
    delete *ppOwned;
}
