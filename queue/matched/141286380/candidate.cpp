struct Iface_141286380 { virtual void v0(); virtual void v1(); virtual void v2(); };
struct Owner_141286380 { char pad[0x18]; Iface_141286380* pChild; };

// 0x0000000141286380
void sub_0000000141286380(Owner_141286380* pThis)
{
    if (pThis->pChild)
        pThis->pChild->v2();
}
