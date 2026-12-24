struct Iface_1413C38A0
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void v7(const void* pData, unsigned long long nSize);
};
struct Obj_1413C38A0 { void* vtbl; Iface_1413C38A0* pTarget; };

// 0x00000001413C38A0
void sub_00000001413C38A0(Obj_1413C38A0* pThis, const void* pData, unsigned long long nSize)
{
    if (nSize)
        pThis->pTarget->v7(pData, nSize);
}
