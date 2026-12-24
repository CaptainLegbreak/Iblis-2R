struct D2Base140DD6F80Strc
{
    char pad0x00[0x38];
};

struct D2Interface140DD6F80Strc
{
    void* p0;                           // 0x00
};

struct D2Object140D52CB0Strc : D2Base140DD6F80Strc, D2Interface140DD6F80Strc
{
};

void sub_0000000140D514C0(D2Object140D52CB0Strc* pObject);   // 0x0000000140D514C0

// Forwards a call made through the object's second base to the object itself.
// 0x0000000140D52CB0
void sub_0000000140D52CB0(D2Interface140DD6F80Strc* pInterface)
{
    sub_0000000140D514C0(static_cast<D2Object140D52CB0Strc*>(pInterface));
}
