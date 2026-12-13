struct D2Interface140F6C060Strc
{
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
};

struct D2Handle140F6C060Strc
{
    void* pValue;                       // 0x00
    D2Handle140F6C060Strc() : pValue(nullptr) {}
    ~D2Handle140F6C060Strc();
};

// 0x0000000140F6C060
D2Handle140F6C060Strc sub_0000000140F6C060(void* pUnused, D2Interface140F6C060Strc* pInterface)
{
    pInterface->Virtual04();
    return D2Handle140F6C060Strc();
}
