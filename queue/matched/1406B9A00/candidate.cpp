struct Allocator_1406B9A00
{
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void Free(void*) = 0;
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_0000000141745468[]; // 0x141745468
struct sub_00000001401C8AB0_Obj;
void sub_00000001401C8AB0(sub_00000001401C8AB0_Obj* pThis);   // 0x00000001401C8AB0
struct Object_0000000140666FD0;
struct Object_0000000140666FD0
{
    ~Object_0000000140666FD0();   // 0x0000000140666FD0
};
void sub_000000014005F410(void*, size_t); // 0x14005F410
// iblis: differs This caller supplies the object and allocation size.
struct Object_1406B9A00
{
    void** volatile vtable;
    char pad[0x88];
    char member[0x248];
    void* volatile data;
    long long tail;
};

// 0x00000001406B9A00
Object_1406B9A00* sub_00000001406B9A00(Object_1406B9A00* p, unsigned flags)
{
    auto allocator = reinterpret_cast<Allocator_1406B9A00*>((char*)&g_0000000141A87F18);
    p->vtable = g_0000000141745468;
    if (void* data = p->data)
        allocator->Free(data);
    sub_00000001401C8AB0((sub_00000001401C8AB0_Obj*)p->member);
    (reinterpret_cast<Object_0000000140666FD0*>(p))->~Object_0000000140666FD0();
    if (flags & 1)
    {
        if (!(flags & 4))
            allocator->Free(p);
        else
            sub_000000014005F410(p, sizeof(*p));
    }
    return p;
}
