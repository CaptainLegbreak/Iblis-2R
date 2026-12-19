// 0x0000000140FB4740 thunk adjustor:CD_140FB4740::sub_0000000140FB3760
struct CA_140FB4740
{
    virtual void sub_0000000140FB3760();
    char pad[16];
};
struct CB_140FB4740
{
    virtual void sub_0000000140FB3760();
};
struct CD_140FB4740 : CA_140FB4740, CB_140FB4740
{
    void sub_0000000140FB3760() override;   // 0x0000000140FB3760
    CD_140FB4740();
};
CD_140FB4740::CD_140FB4740() {}
// non-original: constructor only makes the compiler emit the vtable thunk.

