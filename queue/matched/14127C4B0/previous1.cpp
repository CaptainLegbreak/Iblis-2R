// Generated protobuf file shutdown: deletes each message's default instance and its reflection object, and frees the file's metadata arrays, in
// the order the generated code lists them.
struct Deletable_14127C4B0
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

extern void* g_0000000141E102E8;   // 0x0000000141E102E8
extern void* g_0000000141F679B0;   // 0x0000000141F679B0
extern void* g_0000000141E10300;   // 0x0000000141E10300
extern void* g_0000000141F67970;   // 0x0000000141F67970
extern void* g_0000000141E10320;   // 0x0000000141E10320
extern void* g_0000000141F679E0;   // 0x0000000141F679E0
extern void* g_0000000141E10310;   // 0x0000000141E10310
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* g_0000000141F67958;   // 0x0000000141F67958
extern void* g_0000000141E102E0;   // 0x0000000141E102E0
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* g_0000000141F679B8;   // 0x0000000141F679B8
extern void* g_0000000141E10330;   // 0x0000000141E10330
extern void* g_0000000141F67948;   // 0x0000000141F67948
extern void* g_0000000141E10318;   // 0x0000000141E10318
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* g_0000000141F67990;   // 0x0000000141F67990
extern void* g_0000000141E102F8;   // 0x0000000141E102F8
extern void* g_0000000141F67950;   // 0x0000000141F67950
extern void* g_0000000141F679D8;   // 0x0000000141F679D8
extern void* g_0000000141E10328;   // 0x0000000141E10328
// iblis: differs a plain pointer global here; elsewhere it is the message class's static default_instance_
extern void* g_0000000141F679E8;   // 0x0000000141F679E8
extern void* g_0000000141E102F0;   // 0x0000000141E102F0
extern void* g_0000000141F67978;   // 0x0000000141F67978
extern void* g_0000000141E10308;   // 0x0000000141E10308
extern void* g_0000000141F679F0;   // 0x0000000141F679F0

// 0x000000014127C4B0
void sub_000000014127C4B0()
{
    if (g_0000000141E102E8)
        ((Deletable_14127C4B0*)g_0000000141E102E8)->DeletingDestructor(1);
    if (g_0000000141F679B0)
        ((Deletable_14127C4B0*)g_0000000141F679B0)->DeletingDestructor(1);
    if (g_0000000141E10300)
        ((Deletable_14127C4B0*)g_0000000141E10300)->DeletingDestructor(1);
    if (g_0000000141F67970)
        ((Deletable_14127C4B0*)g_0000000141F67970)->DeletingDestructor(1);
    if (g_0000000141E10320)
        ((Deletable_14127C4B0*)g_0000000141E10320)->DeletingDestructor(1);
    if (g_0000000141F679E0)
        ((Deletable_14127C4B0*)g_0000000141F679E0)->DeletingDestructor(1);
    if (g_0000000141E10310)
        ((Deletable_14127C4B0*)g_0000000141E10310)->DeletingDestructor(1);
    if (g_0000000141F67958)
        ((Deletable_14127C4B0*)g_0000000141F67958)->DeletingDestructor(1);
    if (g_0000000141E102E0)
        ((Deletable_14127C4B0*)g_0000000141E102E0)->DeletingDestructor(1);
    if (g_0000000141F679B8)
        ((Deletable_14127C4B0*)g_0000000141F679B8)->DeletingDestructor(1);
    if (g_0000000141E10330)
        ((Deletable_14127C4B0*)g_0000000141E10330)->DeletingDestructor(1);
    if (g_0000000141F67948)
        ((Deletable_14127C4B0*)g_0000000141F67948)->DeletingDestructor(1);
    if (g_0000000141E10318)
        ((Deletable_14127C4B0*)g_0000000141E10318)->DeletingDestructor(1);
    if (g_0000000141F67990)
        ((Deletable_14127C4B0*)g_0000000141F67990)->DeletingDestructor(1);
    if (g_0000000141E102F8)
        ((Deletable_14127C4B0*)g_0000000141E102F8)->DeletingDestructor(1);
    {
        IAllocator* pAllocator = GetAllocator();
        if (g_0000000141F67950)
            pAllocator->Free(g_0000000141F67950);
    }
    if (g_0000000141F679D8)
        ((Deletable_14127C4B0*)g_0000000141F679D8)->DeletingDestructor(1);
    if (g_0000000141E10328)
        ((Deletable_14127C4B0*)g_0000000141E10328)->DeletingDestructor(1);
    if (g_0000000141F679E8)
        ((Deletable_14127C4B0*)g_0000000141F679E8)->DeletingDestructor(1);
    if (g_0000000141E102F0)
        ((Deletable_14127C4B0*)g_0000000141E102F0)->DeletingDestructor(1);
    if (g_0000000141F67978)
        ((Deletable_14127C4B0*)g_0000000141F67978)->DeletingDestructor(1);
    if (g_0000000141E10308)
        ((Deletable_14127C4B0*)g_0000000141E10308)->DeletingDestructor(1);
    if (g_0000000141F679F0)
        ((Deletable_14127C4B0*)g_0000000141F679F0)->DeletingDestructor(1);
}
