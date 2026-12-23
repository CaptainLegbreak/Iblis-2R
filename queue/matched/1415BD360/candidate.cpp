// Frees a global buffer through the global allocator object unless its capacity marks it as not owned,
// then clears the pointer.
struct GlobalAllocator_1415BD360
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0
extern long long g_0000000141E527B8;   // 0x0000000141E527B8
struct Element_14099FB00;
extern Element_14099FB00* g_0000000141E527A8;   // 0x0000000141E527A8

// 0x00000001415BD360
void sub_00000001415BD360()
{
    if (g_0000000141E527B8 < 0)
        return;
    if ((void*)g_0000000141E527A8)
        reinterpret_cast<GlobalAllocator_1415BD360*>(&g_0000000141D0CEA0)->Free((void*)g_0000000141E527A8);
    g_0000000141E527A8 = (Element_14099FB00*)nullptr;
}
