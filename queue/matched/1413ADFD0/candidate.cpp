struct Iface_1413ADFD0 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(void* pArg); };
struct Mid_1413ADFD0 { void* vtbl; Iface_1413ADFD0* pTarget; };
struct Obj_1413ADFD0 { void* vtbl; Mid_1413ADFD0* pMid; };

// 0x00000001413ADFD0
void sub_00000001413ADFD0(Obj_1413ADFD0* pThis, void** ppArg)
{
    pThis->pMid->pTarget->v6(*ppArg);
}
