struct Iface_14143CE60 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(void* pArg); };
struct Mid_14143CE60 { void* vtbl; Iface_14143CE60* pTarget; };
struct Obj_14143CE60 { void* vtbl; Mid_14143CE60* pMid; };

// 0x000000014143CE60
void sub_000000014143CE60(Obj_14143CE60* pThis, void** ppArg)
{
    pThis->pMid->pTarget->v6(*ppArg);
}
