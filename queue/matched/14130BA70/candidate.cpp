struct Iface_14130BA70 { virtual void v0(); virtual void v1(); virtual void v2(); };
struct Owner_14130BA70 { char pad[0x18]; Iface_14130BA70* pChild; };

// 0x000000014130BA70
void sub_000000014130BA70(Owner_14130BA70* pThis)
{
    if (pThis->pChild)
        pThis->pChild->v2();
}
