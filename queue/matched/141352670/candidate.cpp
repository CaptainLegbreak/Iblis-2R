struct Iface_141352670 { virtual void v0(); virtual void v1(); };
struct Owner_141352670 { char pad[0x180]; Iface_141352670* pChild; };
struct Obj_141352670 { void* vtbl; Owner_141352670* pOwner; };

// 0x0000000141352670
void sub_0000000141352670(Obj_141352670* pThis)
{
    pThis->pOwner->pChild->v1();
}
