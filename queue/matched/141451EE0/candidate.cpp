struct Iface_141451EE0
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void v7(const void* pData, unsigned long long nSize);
};
struct Obj_141451EE0 { void* vtbl; Iface_141451EE0* pTarget; };

// 0x0000000141451EE0
void sub_0000000141451EE0(Obj_141451EE0* pThis, const void* pData, unsigned long long nSize)
{
    if (nSize)
        pThis->pTarget->v7(pData, nSize);
}
