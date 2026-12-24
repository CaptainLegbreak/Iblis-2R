struct Iface_1412D0DA0 { virtual void v0(); virtual void v1(); };
struct Owner_1412D0DA0 { char pad[0x180]; Iface_1412D0DA0* pChild; };
struct Obj_1412D0DA0 { void* vtbl; Owner_1412D0DA0* pOwner; };

// 0x00000001412D0DA0
void sub_00000001412D0DA0(Obj_1412D0DA0* pThis)
{
    pThis->pOwner->pChild->v1();
}
