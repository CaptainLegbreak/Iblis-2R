struct Iface_1413AC4D0 { virtual void v0(); virtual void v1(); virtual void v2(void* pA, void* pB); };
struct Obj_1413AC4D0 { void* vtbl; Iface_1413AC4D0* pTarget; };

// 0x00000001413AC4D0
void sub_00000001413AC4D0(Obj_1413AC4D0* pThis, void** ppA, void** ppB)
{
    pThis->pTarget->v2(*ppA, *ppB);
}
