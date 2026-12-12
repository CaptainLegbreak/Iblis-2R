struct Iface_1407FBB90 { virtual void v0(); virtual void** v1(); };

// 0x00000001407FBB90
void* sub_00000001407FBB90(Iface_1407FBB90* pThis)
{
    return *pThis->v1();
}
