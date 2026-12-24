struct Iface_1412EAF90 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); };
struct Owner_1412EAF90 { char pad[0x210]; void* pEmbeddedVtbl; };
struct Obj_1412EAF90 { void* vtbl; Owner_1412EAF90* pOwner; };

// 0x00000001412EAF90
void sub_00000001412EAF90(Obj_1412EAF90* pThis)
{
    reinterpret_cast<Iface_1412EAF90*>(&pThis->pOwner->pEmbeddedVtbl)->v7();
}
