struct D2Base140DD6F80Strc
{
    char pad0x00[0x38];
};

struct D2Interface140DD6F80Strc
{
    void* p0;                           // 0x00
};

struct D2Object140DD6F80Strc : D2Base140DD6F80Strc, D2Interface140DD6F80Strc
{
};

void sub_0000000140DD5790(D2Object140DD6F80Strc* pObject);   // 0x0000000140DD5790

// Forwards a call made through the object's second base to the object itself.
// 0x0000000140DD6F80
void sub_0000000140DD6F80(D2Interface140DD6F80Strc* pInterface)
{
    sub_0000000140DD5790(static_cast<D2Object140DD6F80Strc*>(pInterface));
}
