struct Object_0000000141527E90
{
    virtual void Destroy(unsigned int nFlags);
};
struct IAllocator_0000000141527E90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern Object_0000000141527E90* g_0000000141D39D60;   // 0x0000000141D39D60
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

// 0x0000000141527E90
void sub_0000000141527E90()
{
    Object_0000000141527E90* pObject = g_0000000141D39D60;
    if (pObject)
    {
        pObject->Destroy(0);
        (&g_0000000141998D18)->Free(pObject);
    }
}
