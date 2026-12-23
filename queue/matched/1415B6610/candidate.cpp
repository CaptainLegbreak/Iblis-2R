struct Object_00000001415B6610
{
    virtual void Destroy(unsigned int nFlags);
};
struct IAllocator_00000001415B6610
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern Object_00000001415B6610* g_0000000141E28FE0;   // 0x0000000141E28FE0
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
// iblis: differs the allocator object is called through its vtable here; char[] elsewhere only takes its address

// 0x00000001415B6610
void sub_00000001415B6610()
{
    Object_00000001415B6610* pObject = g_0000000141E28FE0;
    if (pObject)
    {
        pObject->Destroy(0);
        ((IAllocator_00000001415B6610*)g_0000000141A87F18)->Free(pObject);
    }
}
