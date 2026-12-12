struct Iface_14130BA50 { virtual void v0(); virtual void v1(); virtual void v2(); };
struct Owner_14130BA50 { char pad[0x18]; Iface_14130BA50* pChild; };

// 0x000000014130BA50
void sub_000000014130BA50(Owner_14130BA50* pThis)
{
    if (pThis->pChild)
        pThis->pChild->v1();
}
