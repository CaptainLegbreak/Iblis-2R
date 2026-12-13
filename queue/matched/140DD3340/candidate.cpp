struct D2Base140DD3340Strc
{
    char pad0x00[0x38];
};

struct D2Interface140DD3340Strc
{
    void* p0;                           // 0x00
};

struct D2Object140DD3340Strc : D2Base140DD3340Strc, D2Interface140DD3340Strc
{
};

void sub_0000000140DD2880(D2Object140DD3340Strc* pObject);   // 0x0000000140DD2880

// Forwards a call made through the object's second base to the object itself.
// 0x0000000140DD3340
void sub_0000000140DD3340(D2Interface140DD3340Strc* pInterface)
{
    sub_0000000140DD2880(static_cast<D2Object140DD3340Strc*>(pInterface));
}
