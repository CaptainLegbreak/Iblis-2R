// Converts the second argument with sub_000000014130E370 and passes the result on with the first.
void* sub_000000014130E370(void* pValue);   // 0x000000014130E370
struct Binding_14130E0A0;
struct Source_14130E0A0;
void sub_000000014130E0A0(Binding_14130E0A0* pThis, Source_14130E0A0* pSource);   // 0x000000014130E0A0

// 0x000000014130D1F0
void sub_000000014130D1F0(void* pThis, void* pValue)
{
    sub_000000014130E0A0((Binding_14130E0A0*)pThis, (Source_14130E0A0*)(sub_000000014130E370(pValue)));
}
