struct Iface_14131D670 { virtual void v0(); virtual void v1(); virtual void v2(void* pA, void* pB); };
struct Obj_14131D670 { void* vtbl; Iface_14131D670* pTarget; };

// 0x000000014131D670
void sub_000000014131D670(Obj_14131D670* pThis, void** ppA, void** ppB)
{
    pThis->pTarget->v2(*ppA, *ppB);
}
