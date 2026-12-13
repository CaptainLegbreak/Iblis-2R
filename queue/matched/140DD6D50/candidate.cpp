struct D2Base140DD6D50Strc
{
    char pad0x00[0x38];
};

struct D2Interface140DD6D50Strc
{
    void* p0;                           // 0x00
};

struct D2Object140DD6D50Strc : D2Base140DD6D50Strc, D2Interface140DD6D50Strc
{
};

void sub_0000000140DD5220(D2Object140DD6D50Strc* pObject);   // 0x0000000140DD5220

// Forwards a call made through the object's second base to the object itself.
// 0x0000000140DD6D50
void sub_0000000140DD6D50(D2Interface140DD6D50Strc* pInterface)
{
    sub_0000000140DD5220(static_cast<D2Object140DD6D50Strc*>(pInterface));
}
