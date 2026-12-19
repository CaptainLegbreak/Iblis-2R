// 0x000000014135FFB0 thunk adjustor:CD_14135FFB0::sub_000000014135F560
struct CA_14135FFB0
{
    virtual void sub_000000014135F560();
};
struct CB_14135FFB0
{
    virtual void sub_000000014135F560();
};
struct CD_14135FFB0 : CA_14135FFB0, CB_14135FFB0
{
    void sub_000000014135F560() override;   // 0x000000014135F560
    CD_14135FFB0();
};
CD_14135FFB0::CD_14135FFB0() {}
// non-original: constructor only makes the compiler emit the vtable thunk.

