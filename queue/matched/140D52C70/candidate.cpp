struct D2Base140DD6F40Strc
{
    char pad0x00[0x38];
};

struct D2Interface140DD6F40Strc
{
    void* p0;                           // 0x00
};

struct D2Object140D52C70Strc : D2Base140DD6F40Strc, D2Interface140DD6F40Strc
{
};

void sub_0000000140D517B0(D2Object140D52C70Strc* pObject, void* pArg1);   // 0x0000000140D517B0

// Forwards a call made through the object's second base to the object itself.
// 0x0000000140D52C70
void sub_0000000140D52C70(D2Interface140DD6F40Strc* pInterface, void* pArg1)
{
    sub_0000000140D517B0(static_cast<D2Object140D52C70Strc*>(pInterface), pArg1);
}
