struct sub_0000000141097990_Target { virtual void A(); virtual void Call(int* pValue); };
struct sub_0000000141097990_Obj { void* pVtbl; unsigned long long uHolder; char pad[0x20]; int nValue; };

// 0x0000000141097990
void sub_0000000141097990(sub_0000000141097990_Obj* pThis)
{
    int nValue = pThis->nValue;
    sub_0000000141097990_Target* pTarget = (sub_0000000141097990_Target*)&pThis->uHolder;
    if (*(unsigned char*)pTarget & 1)
        pTarget = (sub_0000000141097990_Target*)(*(unsigned long long*)pTarget & ~1ull);
    pTarget->Call(&nValue);
}
