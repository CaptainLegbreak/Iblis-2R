// Converts the second argument with sub_000000014139D1D0 and passes the result on with the first.
void* sub_000000014139D1D0(void* pValue);   // 0x000000014139D1D0
struct Binding_14139CF00;
struct Source_14139CF00;
void sub_000000014139CF00(Binding_14139CF00* pThis, Source_14139CF00* pSource);   // 0x000000014139CF00

// 0x000000014139C050
void sub_000000014139C050(void* pThis, void* pValue)
{
    sub_000000014139CF00((Binding_14139CF00*)pThis, (Source_14139CF00*)(sub_000000014139D1D0(pValue)));
}
