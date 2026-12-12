// std::bad_cast's constructor (inline in the C++ headers), written as stores: the exception data, then the vtable.
extern const void* const g_00000001415E6BB8[];   // 0x00000001415E6BB8

struct sub_0000000141530390Strc
{
    const void* const* pVTable;
    const char* szWhat;
    unsigned long long bDoFree;
};

// 0x0000000141530390
sub_0000000141530390Strc* sub_0000000141530390(sub_0000000141530390Strc* p)
{
    p->bDoFree = 0;
    p->szWhat = "bad cast";
    p->pVTable = g_00000001415E6BB8;
    return p;
}
