// 0x00000001412D53B0 thunk adjustor:CD_1412D53B0::sub_00000001412D4790
struct CA_1412D53B0
{
    virtual void sub_00000001412D4790();
};
struct CB_1412D53B0
{
    virtual void sub_00000001412D4790();
};
struct CD_1412D53B0 : CA_1412D53B0, CB_1412D53B0
{
    void sub_00000001412D4790() override;   // 0x00000001412D4790
    CD_1412D53B0();
};
CD_1412D53B0::CD_1412D53B0() {}
// non-original: constructor only makes the compiler emit the vtable thunk.

