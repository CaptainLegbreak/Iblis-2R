// 0x0000000140FA0F30 thunk adjustor:CD_140FA0F30::sub_0000000140F9FFC0
struct CA_140FA0F30
{
    virtual void sub_0000000140F9FFC0();
    char pad[16];
};
struct CB_140FA0F30
{
    virtual void sub_0000000140F9FFC0();
};
struct CD_140FA0F30 : CA_140FA0F30, CB_140FA0F30
{
    void sub_0000000140F9FFC0() override;   // 0x0000000140F9FFC0
    CD_140FA0F30();
};
CD_140FA0F30::CD_140FA0F30() {}
// non-original: constructor only makes the compiler emit the vtable thunk.

