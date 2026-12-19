// 0x0000000140FA8580 thunk adjustor:CD_140FA8580::sub_0000000140FA61E0
struct CA_140FA8580
{
    virtual void sub_0000000140FA61E0();
    char pad[312];
};
struct CB_140FA8580
{
    virtual void sub_0000000140FA61E0();
};
struct CD_140FA8580 : CA_140FA8580, CB_140FA8580
{
    void sub_0000000140FA61E0() override;   // 0x0000000140FA61E0
    CD_140FA8580();
};
CD_140FA8580::CD_140FA8580() {}
// non-original: constructor only makes the compiler emit the vtable thunk.

