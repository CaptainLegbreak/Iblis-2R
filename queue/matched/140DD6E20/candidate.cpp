struct D2Base140DD6E20Strc
{
    char pad0x00[0x38];
};

struct D2Interface140DD6E20Strc
{
    void* p0;                           // 0x00
};

struct D2Object140DD6E20Strc : D2Base140DD6E20Strc, D2Interface140DD6E20Strc
{
};

struct sub_0000000140DD5710_Screen;
int sub_0000000140DD5710(sub_0000000140DD5710_Screen* pScreen);   // 0x0000000140DD5710

// Forwards a call made through the object's second base to the object itself.
// 0x0000000140DD6E20
void sub_0000000140DD6E20(D2Interface140DD6E20Strc* pInterface)
{
    sub_0000000140DD5710((sub_0000000140DD5710_Screen*)(static_cast<D2Object140DD6E20Strc*>(pInterface)));
}
