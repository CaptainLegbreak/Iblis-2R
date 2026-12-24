struct Iface_1412863A0 { virtual void v0(); virtual void v1(); virtual void v2(); };
struct Owner_1412863A0 { char pad[0x28]; Iface_1412863A0* pChild; };

// 0x00000001412863A0
void sub_00000001412863A0(Owner_1412863A0* pThis)
{
    if (pThis->pChild)
        pThis->pChild->v1();
}
