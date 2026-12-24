struct Iface_1412EAFB0 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); };
struct Owner_1412EAFB0 { char pad[0x210]; void* pEmbeddedVtbl; };
struct Obj_1412EAFB0 { void* vtbl; Owner_1412EAFB0* pOwner; };

// 0x00000001412EAFB0
void sub_00000001412EAFB0(Obj_1412EAFB0* pThis)
{
    reinterpret_cast<Iface_1412EAFB0*>(&pThis->pOwner->pEmbeddedVtbl)->v10();
}
