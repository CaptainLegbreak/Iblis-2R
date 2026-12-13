// Converts the second argument with sub_000000014139D1D0 and passes the result on with the first.
void* sub_000000014139D1D0(void* pValue);   // 0x000000014139D1D0
void sub_000000014139CF00(void* pThis, void* pConverted);   // 0x000000014139CF00

// 0x000000014139C050
void sub_000000014139C050(void* pThis, void* pValue)
{
    sub_000000014139CF00(pThis, sub_000000014139D1D0(pValue));
}
