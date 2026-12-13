struct D2Base140DD6F60Strc
{
    char pad0x00[0x38];
};

struct D2Interface140DD6F60Strc
{
    void* p0;                           // 0x00
};

struct D2Object140DD6F60Strc : D2Base140DD6F60Strc, D2Interface140DD6F60Strc
{
};

void sub_0000000140DD5E00(D2Object140DD6F60Strc* pObject, void* pArg1, void* pArg2, void* pArg3);   // 0x0000000140DD5E00

// Forwards a call made through the object's second base to the object itself.
// 0x0000000140DD6F60
void sub_0000000140DD6F60(D2Interface140DD6F60Strc* pInterface, void* pArg1, void* pArg2, void* pArg3)
{
    sub_0000000140DD5E00(static_cast<D2Object140DD6F60Strc*>(pInterface), pArg1, pArg2, pArg3);
}
