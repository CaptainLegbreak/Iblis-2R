struct OutStream_140326880;
OutStream_140326880* sub_0000000140326880(OutStream_140326880* pStream, unsigned long long nValue);   // 0x0000000140326880

struct Inner_141329540 { char pad[0x178]; void* pAlt; void* pDefault; };
struct Obj_141329540 { void* vtbl; Inner_141329540* pInner; };

// 0x0000000141329540
void sub_0000000141329540(Obj_141329540* p, void* a, void* unused, const bool* pFlag)
{
    Inner_141329540* pInner = p->pInner;
    void* pValue = pInner->pDefault;
    if (*pFlag)
        pValue = pInner->pAlt;
    sub_0000000140326880((OutStream_140326880*)a, (unsigned long long)pValue);
}
