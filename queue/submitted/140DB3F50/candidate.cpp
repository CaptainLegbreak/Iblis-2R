struct D2Base140DB3F50Strc
{
    char pad0x00[0x38];
};

struct D2Interface140DB3F50Strc
{
    void* p0;                           // 0x00
};

struct D2Object140DB3F50Strc : D2Base140DB3F50Strc, D2Interface140DB3F50Strc
{
};

void sub_0000000140DB3940(D2Object140DB3F50Strc* pObject, void* pArg1, void* pArg2);   // 0x0000000140DB3940

// Forwards a call made through the object's second base to the object itself.
// 0x0000000140DB3F50
void sub_0000000140DB3F50(D2Interface140DB3F50Strc* pInterface, void* pArg1, void* pArg2)
{
    sub_0000000140DB3940(static_cast<D2Object140DB3F50Strc*>(pInterface), pArg1, pArg2);
}
