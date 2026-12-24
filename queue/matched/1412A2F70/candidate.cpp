struct OutStream_1402DD390;
OutStream_1402DD390* sub_00000001402DD390(OutStream_1402DD390* pStream, unsigned long long nValue);   // 0x00000001402DD390

struct Inner_1412A2F70 { char pad[0x178]; void* pAlt; void* pDefault; };
struct Obj_1412A2F70 { void* vtbl; Inner_1412A2F70* pInner; };

// 0x00000001412A2F70
void sub_00000001412A2F70(Obj_1412A2F70* p, void* a, void* unused, const bool* pFlag)
{
    Inner_1412A2F70* pInner = p->pInner;
    void* pValue = pInner->pDefault;
    if (*pFlag)
        pValue = pInner->pAlt;
    sub_00000001402DD390((OutStream_1402DD390*)a, (unsigned long long)pValue);
}
