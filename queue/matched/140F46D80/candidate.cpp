struct Iface_140F46D80 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual bool v5(); };
struct Obj_140F46D80 { char pad[0x18]; Iface_140F46D80* pChild; };

// 0x0000000140F46D80
bool sub_0000000140F46D80(Obj_140F46D80* pThis)
{
    if (!pThis->pChild)
        return false;
    return pThis->pChild->v5();
}
