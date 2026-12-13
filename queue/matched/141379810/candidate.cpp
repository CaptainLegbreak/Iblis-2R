struct Iface_141379810 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); };
struct Owner_141379810 { char pad[0x210]; void* pEmbeddedVtbl; };
struct Obj_141379810 { void* vtbl; Owner_141379810* pOwner; };

// 0x0000000141379810
void sub_0000000141379810(Obj_141379810* pThis)
{
    reinterpret_cast<Iface_141379810*>(&pThis->pOwner->pEmbeddedVtbl)->v10();
}
