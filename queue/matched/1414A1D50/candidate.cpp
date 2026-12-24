// std::bad_cast's constructor (inline in the C++ headers), written as stores: the exception data, then the vtable.
extern const void* const g_0000000141558BB8[];   // 0x0000000141558BB8

struct sub_00000001414A1D50Strc
{
    const void* const* pVTable;
    const char* szWhat;
    unsigned long long bDoFree;
};

// 0x00000001414A1D50
sub_00000001414A1D50Strc* sub_00000001414A1D50(sub_00000001414A1D50Strc* p)
{
    p->bDoFree = 0;
    p->szWhat = "bad cast";
    p->pVTable = g_0000000141558BB8;
    return p;
}
