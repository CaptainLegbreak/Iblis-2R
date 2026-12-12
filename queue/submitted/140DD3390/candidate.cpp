struct D2Base140DD3390Strc
{
    char pad0x00[0x38];
};

struct D2Interface140DD3390Strc
{
    void* p0;                           // 0x00
};

struct D2Object140DD3390Strc : D2Base140DD3390Strc, D2Interface140DD3390Strc
{
};

void sub_0000000140DD30F0(D2Object140DD3390Strc* pObject, void* pArg1, void* pArg2, void* pArg3);   // 0x0000000140DD30F0

// Forwards a call made through the object's second base to the object itself.
// 0x0000000140DD3390
void sub_0000000140DD3390(D2Interface140DD3390Strc* pInterface, void* pArg1, void* pArg2, void* pArg3)
{
    sub_0000000140DD30F0(static_cast<D2Object140DD3390Strc*>(pInterface), pArg1, pArg2, pArg3);
}
