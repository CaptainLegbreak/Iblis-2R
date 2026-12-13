struct Iface_1413797F0 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); };
struct Owner_1413797F0 { char pad[0x210]; void* pEmbeddedVtbl; };
struct Obj_1413797F0 { void* vtbl; Owner_1413797F0* pOwner; };

// 0x00000001413797F0
void sub_00000001413797F0(Obj_1413797F0* pThis)
{
    reinterpret_cast<Iface_1413797F0*>(&pThis->pOwner->pEmbeddedVtbl)->v7();
}
