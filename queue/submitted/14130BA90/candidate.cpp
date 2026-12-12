struct Iface_14130BA90 { virtual void v0(); virtual void v1(); virtual void v2(); };
struct Owner_14130BA90 { char pad[0x28]; Iface_14130BA90* pChild; };

// 0x000000014130BA90
void sub_000000014130BA90(Owner_14130BA90* pThis)
{
    if (pThis->pChild)
        pThis->pChild->v1();
}
