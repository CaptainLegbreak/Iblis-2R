struct Iface_140FCB050 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual bool v5(); };
struct Obj_140FCB050 { char pad[0x18]; Iface_140FCB050* pChild; };

// 0x0000000140FCB050
bool sub_0000000140FCB050(Obj_140FCB050* pThis)
{
    if (!pThis->pChild)
        return false;
    return pThis->pChild->v5();
}
