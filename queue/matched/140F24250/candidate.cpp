// 0x0000000140F24250 thunk adjustor:CD_140F24250::sub_0000000140F21EB0
struct CA_140F24250
{
    virtual void sub_0000000140F21EB0();
    char pad[312];
};
struct CB_140F24250
{
    virtual void sub_0000000140F21EB0();
};
struct CD_140F24250 : CA_140F24250, CB_140F24250
{
    void sub_0000000140F21EB0() override;   // 0x0000000140F21EB0
    CD_140F24250();
};
CD_140F24250::CD_140F24250() {}
// non-original: constructor only makes the compiler emit the vtable thunk.

