// Generated protobuf file shutdown: deletes each message's default instance and its reflection object, and frees the file's metadata arrays, in
// the order the generated code lists them.
struct Deletable_1411D0850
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

extern void* g_0000000141E0FBF8;   // 0x0000000141E0FBF8
extern void* g_0000000141F66A78;   // 0x0000000141F66A78
extern void* g_0000000141F66A88;   // 0x0000000141F66A88
extern void* g_0000000141E0FC18;   // 0x0000000141E0FC18
extern void* g_0000000141F66AD0;   // 0x0000000141F66AD0
extern void* g_0000000141E0FC08;   // 0x0000000141E0FC08
extern void* g_0000000141F66B40;   // 0x0000000141F66B40
extern void* g_0000000141E0FC48;   // 0x0000000141E0FC48
extern void* g_0000000141F66AE8;   // 0x0000000141F66AE8
extern void* g_0000000141E0FC00;   // 0x0000000141E0FC00
extern void* g_0000000141F66A90;   // 0x0000000141F66A90
extern void* g_0000000141E0FBF0;   // 0x0000000141E0FBF0
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* g_0000000141F66B18;   // 0x0000000141F66B18
extern void* g_0000000141E0FC40;   // 0x0000000141E0FC40
extern void* g_0000000141F66B20;   // 0x0000000141F66B20
extern void* g_0000000141E0FC10;   // 0x0000000141E0FC10
extern void* g_0000000141F66A80;   // 0x0000000141F66A80
extern void* g_0000000141E0FC30;   // 0x0000000141E0FC30
extern void* g_0000000141F66B10;   // 0x0000000141F66B10
extern void* g_0000000141E0FC38;   // 0x0000000141E0FC38
extern void* g_0000000141F66AF8;   // 0x0000000141F66AF8
extern void* g_0000000141E0FC50;   // 0x0000000141E0FC50
extern void* g_0000000141F66AF0;   // 0x0000000141F66AF0
extern void* g_0000000141E0FC20;   // 0x0000000141E0FC20
extern void* g_0000000141F66A70;   // 0x0000000141F66A70
extern void* g_0000000141E0FC28;   // 0x0000000141E0FC28
extern void* g_0000000141F66B00;   // 0x0000000141F66B00

// 0x00000001411D0850
void sub_00000001411D0850()
{
    if (g_0000000141E0FBF8)
        ((Deletable_1411D0850*)g_0000000141E0FBF8)->DeletingDestructor(1);
    {
        IAllocator* pAllocator = GetAllocator();
        if (g_0000000141F66A78)
            pAllocator->Free(g_0000000141F66A78);
    }
    if (g_0000000141F66A88)
        ((Deletable_1411D0850*)g_0000000141F66A88)->DeletingDestructor(1);
    if (g_0000000141E0FC18)
        ((Deletable_1411D0850*)g_0000000141E0FC18)->DeletingDestructor(1);
    if (g_0000000141F66AD0)
        ((Deletable_1411D0850*)g_0000000141F66AD0)->DeletingDestructor(1);
    if (g_0000000141E0FC08)
        ((Deletable_1411D0850*)g_0000000141E0FC08)->DeletingDestructor(1);
    if (g_0000000141F66B40)
        ((Deletable_1411D0850*)g_0000000141F66B40)->DeletingDestructor(1);
    if (g_0000000141E0FC48)
        ((Deletable_1411D0850*)g_0000000141E0FC48)->DeletingDestructor(1);
    if (g_0000000141F66AE8)
        ((Deletable_1411D0850*)g_0000000141F66AE8)->DeletingDestructor(1);
    if (g_0000000141E0FC00)
        ((Deletable_1411D0850*)g_0000000141E0FC00)->DeletingDestructor(1);
    if (g_0000000141F66A90)
        ((Deletable_1411D0850*)g_0000000141F66A90)->DeletingDestructor(1);
    if (g_0000000141E0FBF0)
        ((Deletable_1411D0850*)g_0000000141E0FBF0)->DeletingDestructor(1);
    if (g_0000000141F66B18)
        ((Deletable_1411D0850*)g_0000000141F66B18)->DeletingDestructor(1);
    if (g_0000000141E0FC40)
        ((Deletable_1411D0850*)g_0000000141E0FC40)->DeletingDestructor(1);
    if (g_0000000141F66B20)
        ((Deletable_1411D0850*)g_0000000141F66B20)->DeletingDestructor(1);
    if (g_0000000141E0FC10)
        ((Deletable_1411D0850*)g_0000000141E0FC10)->DeletingDestructor(1);
    if (g_0000000141F66A80)
        ((Deletable_1411D0850*)g_0000000141F66A80)->DeletingDestructor(1);
    if (g_0000000141E0FC30)
        ((Deletable_1411D0850*)g_0000000141E0FC30)->DeletingDestructor(1);
    if (g_0000000141F66B10)
        ((Deletable_1411D0850*)g_0000000141F66B10)->DeletingDestructor(1);
    if (g_0000000141E0FC38)
        ((Deletable_1411D0850*)g_0000000141E0FC38)->DeletingDestructor(1);
    if (g_0000000141F66AF8)
        ((Deletable_1411D0850*)g_0000000141F66AF8)->DeletingDestructor(1);
    if (g_0000000141E0FC50)
        ((Deletable_1411D0850*)g_0000000141E0FC50)->DeletingDestructor(1);
    if (g_0000000141F66AF0)
        ((Deletable_1411D0850*)g_0000000141F66AF0)->DeletingDestructor(1);
    if (g_0000000141E0FC20)
        ((Deletable_1411D0850*)g_0000000141E0FC20)->DeletingDestructor(1);
    if (g_0000000141F66A70)
        ((Deletable_1411D0850*)g_0000000141F66A70)->DeletingDestructor(1);
    if (g_0000000141E0FC28)
        ((Deletable_1411D0850*)g_0000000141E0FC28)->DeletingDestructor(1);
    if (g_0000000141F66B00)
        ((Deletable_1411D0850*)g_0000000141F66B00)->DeletingDestructor(1);
}
