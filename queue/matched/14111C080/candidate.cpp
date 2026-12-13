struct sub_000000014111C080_Target { virtual void A(); virtual void Call(int* pValue); };
struct sub_000000014111C080_Obj { void* pVtbl; unsigned long long uHolder; char pad[0x20]; int nValue; };

// 0x000000014111C080
void sub_000000014111C080(sub_000000014111C080_Obj* pThis)
{
    int nValue = pThis->nValue;
    sub_000000014111C080_Target* pTarget = (sub_000000014111C080_Target*)&pThis->uHolder;
    if (*(unsigned char*)pTarget & 1)
        pTarget = (sub_000000014111C080_Target*)(*(unsigned long long*)pTarget & ~1ull);
    pTarget->Call(&nValue);
}
