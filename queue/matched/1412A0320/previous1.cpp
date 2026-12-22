// Generated protobuf file shutdown: deletes each message's default instance and its reflection object, and frees the file's metadata arrays, in
// the order the generated code lists them.
struct Deletable_1412A0320
{
    virtual void DeletingDestructor(unsigned int nFlags);
};

struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern void* g_0000000141E10470;   // 0x0000000141E10470
extern void* g_0000000141F67CB8;   // 0x0000000141F67CB8
extern void* g_0000000141E10460;   // 0x0000000141E10460
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* g_0000000141F67C78;   // 0x0000000141F67C78
extern void* g_0000000141E10468;   // 0x0000000141E10468
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* g_0000000141F67C60;   // 0x0000000141F67C60
extern void* g_0000000141E10450;   // 0x0000000141E10450
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* g_0000000141F67C58;   // 0x0000000141F67C58
extern void* g_0000000141E10458;   // 0x0000000141E10458
extern void* g_0000000141F67C80;   // 0x0000000141F67C80
extern void* g_0000000141E10478;   // 0x0000000141E10478
extern void* g_0000000141F67C98;   // 0x0000000141F67C98
extern void* g_0000000141F67CA8;   // 0x0000000141F67CA8

// 0x00000001412A0320
void sub_00000001412A0320()
{
    if (g_0000000141E10470)
        ((Deletable_1412A0320*)g_0000000141E10470)->DeletingDestructor(1);
    if (g_0000000141F67CB8)
        ((Deletable_1412A0320*)g_0000000141F67CB8)->DeletingDestructor(1);
    if (g_0000000141E10460)
        ((Deletable_1412A0320*)g_0000000141E10460)->DeletingDestructor(1);
    if (g_0000000141F67C78)
        ((Deletable_1412A0320*)g_0000000141F67C78)->DeletingDestructor(1);
    if (g_0000000141E10468)
        ((Deletable_1412A0320*)g_0000000141E10468)->DeletingDestructor(1);
    if (g_0000000141F67C60)
        ((Deletable_1412A0320*)g_0000000141F67C60)->DeletingDestructor(1);
    if (g_0000000141E10450)
        ((Deletable_1412A0320*)g_0000000141E10450)->DeletingDestructor(1);
    if (g_0000000141F67C58)
        ((Deletable_1412A0320*)g_0000000141F67C58)->DeletingDestructor(1);
    if (g_0000000141E10458)
        ((Deletable_1412A0320*)g_0000000141E10458)->DeletingDestructor(1);
    if (g_0000000141F67C80)
        ((Deletable_1412A0320*)g_0000000141F67C80)->DeletingDestructor(1);
    if (g_0000000141E10478)
        ((Deletable_1412A0320*)g_0000000141E10478)->DeletingDestructor(1);
    {
        IAllocator* pAllocator = GetAllocator();
        if (g_0000000141F67C98)
            pAllocator->Free(g_0000000141F67C98);
    }
    if (g_0000000141F67CA8)
        ((Deletable_1412A0320*)g_0000000141F67CA8)->DeletingDestructor(1);
}
