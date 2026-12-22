// Generated protobuf file shutdown: deletes each message's default instance and its reflection object, and frees the file's metadata arrays, in
// the order the generated code lists them.
struct Deletable_1411928D0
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

extern void* g_0000000141E0F958;   // 0x0000000141E0F958
extern void* g_0000000141F66510;   // 0x0000000141F66510
extern void* g_0000000141E0F960;   // 0x0000000141E0F960
extern void* g_0000000141F66528;   // 0x0000000141F66528
extern void* g_0000000141E0F978;   // 0x0000000141E0F978
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* g_0000000141F66518;   // 0x0000000141F66518
extern void* g_0000000141E0F948;   // 0x0000000141E0F948
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* g_0000000141F66520;   // 0x0000000141F66520
extern void* g_0000000141E0F950;   // 0x0000000141E0F950
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* g_0000000141F66508;   // 0x0000000141F66508
extern void* g_0000000141E0F970;   // 0x0000000141E0F970
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* g_0000000141F66500;   // 0x0000000141F66500
extern void* g_0000000141E0F968;   // 0x0000000141E0F968

// 0x00000001411928D0
void sub_00000001411928D0()
{
    if (g_0000000141E0F958)
        ((Deletable_1411928D0*)g_0000000141E0F958)->DeletingDestructor(1);
    if (g_0000000141F66510)
        ((Deletable_1411928D0*)g_0000000141F66510)->DeletingDestructor(1);
    if (g_0000000141E0F960)
        ((Deletable_1411928D0*)g_0000000141E0F960)->DeletingDestructor(1);
    if (g_0000000141F66528)
        ((Deletable_1411928D0*)g_0000000141F66528)->DeletingDestructor(1);
    if (g_0000000141E0F978)
        ((Deletable_1411928D0*)g_0000000141E0F978)->DeletingDestructor(1);
    if (g_0000000141F66518)
        ((Deletable_1411928D0*)g_0000000141F66518)->DeletingDestructor(1);
    if (g_0000000141E0F948)
        ((Deletable_1411928D0*)g_0000000141E0F948)->DeletingDestructor(1);
    if (g_0000000141F66520)
        ((Deletable_1411928D0*)g_0000000141F66520)->DeletingDestructor(1);
    if (g_0000000141E0F950)
        ((Deletable_1411928D0*)g_0000000141E0F950)->DeletingDestructor(1);
    if (g_0000000141F66508)
        ((Deletable_1411928D0*)g_0000000141F66508)->DeletingDestructor(1);
    if (g_0000000141E0F970)
        ((Deletable_1411928D0*)g_0000000141E0F970)->DeletingDestructor(1);
    if (g_0000000141F66500)
        ((Deletable_1411928D0*)g_0000000141F66500)->DeletingDestructor(1);
    {
        IAllocator* pAllocator = GetAllocator();
        if (g_0000000141E0F968)
            pAllocator->Free(g_0000000141E0F968);
    }
}
