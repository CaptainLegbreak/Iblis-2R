struct Allocator_14064A250
{
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void Free(void*) = 0;
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_0000000141658890[]; // 0x141658890
struct sub_0000000140186690_Obj;
void sub_0000000140186690(sub_0000000140186690_Obj* pThis);   // 0x0000000140186690
struct Object_00000001405F7690;
struct Object_00000001405F7690
{
    ~Object_00000001405F7690();   // 0x00000001405F7690
};
void sub_0000000140063C80(void*, size_t); // 0x140063C80
// iblis: differs This caller supplies the object and allocation size.
struct Object_14064A250
{
    void** volatile vtable;
    char pad[0x88];
    char member[0x248];
    void* volatile data;
    long long tail;
};

// 0x000000014064A250
Object_14064A250* sub_000000014064A250(Object_14064A250* p, unsigned flags)
{
    auto allocator = reinterpret_cast<Allocator_14064A250*>((char*)&g_0000000141998D18);
    p->vtable = g_0000000141658890;
    if (void* data = p->data)
        allocator->Free(data);
    sub_0000000140186690((sub_0000000140186690_Obj*)p->member);
    (reinterpret_cast<Object_00000001405F7690*>(p))->~Object_00000001405F7690();
    if (flags & 1)
    {
        if (!(flags & 4))
            allocator->Free(p);
        else
            sub_0000000140063C80(p, sizeof(*p));
    }
    return p;
}
