struct Iface_141286360 { virtual void v0(); virtual void v1(); virtual void v2(); };
struct Owner_141286360 { char pad[0x18]; Iface_141286360* pChild; };

// 0x0000000141286360
void sub_0000000141286360(Owner_141286360* pThis)
{
    if (pThis->pChild)
        pThis->pChild->v1();
}
