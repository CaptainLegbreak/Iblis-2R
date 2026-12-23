struct Allocator_1406C35F0
{
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void Free(void*) = 0;
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_0000000141746540[]; // 0x141746540
struct sub_00000001401C8AB0_Obj;
void sub_00000001401C8AB0(sub_00000001401C8AB0_Obj*); // 0x1401C8AB0
void sub_00000001406C4BE0(void*); // 0x1406C4BE0
struct EntryArray_1406C4F80;
void sub_00000001406C4F80(EntryArray_1406C4F80*); // 0x1406C4F80
void sub_000000014005F410(void*, size_t); // 0x14005F410
// iblis: differs the verified tree declares this as a no-argument ret stub; this call passes the object and size as the original does
struct Object_0000000140666FD0;
void sub_0000000140666FD0(Object_0000000140666FD0*); // 0x140666FD0
// iblis: differs the verified tree declares this as ~Object_0000000140666FD0; the call is the same base teardown
// iblis: differs This caller supplies the object and allocation size.
struct Object_1406C35F0
{
    void** volatile vtable;     // 0x00
    char pad08[0x88];
    unsigned char bAt90;        // 0x90
    char pad91[0x0f];
    unsigned char bAtA0;        // 0xA0
    char padA1[0x0f];
    unsigned char bAtB0;        // 0xB0
    char padB1[0x0f];
    char memberC0[0x28];        // 0xC0
    void* volatile pAtE8;       // 0xE8
    char padF0[0x10];
    char member100[0x230];      // 0x100
    char member330[0x238];      // 0x330
};

// 0x00000001406C35F0
Object_1406C35F0* sub_00000001406C35F0(Object_1406C35F0* p, unsigned flags)
{
    auto allocator = reinterpret_cast<Allocator_1406C35F0*>((char*)&g_0000000141A87F18);
    p->vtable = g_0000000141746540;
    if (p->bAt90)
        sub_00000001406C4BE0(p);
    sub_00000001401C8AB0(reinterpret_cast<sub_00000001401C8AB0_Obj*>(p->member330));
    sub_00000001401C8AB0(reinterpret_cast<sub_00000001401C8AB0_Obj*>(p->member100));
    if (void* pData = p->pAtE8)
        allocator->Free(pData);
    sub_00000001406C4F80(reinterpret_cast<EntryArray_1406C4F80*>(p->memberC0));
    p->bAtB0 = 0;
    p->bAtA0 = 0;
    sub_0000000140666FD0(reinterpret_cast<Object_0000000140666FD0*>(p));
    if (flags & 1)
    {
        if (!(flags & 4))
            allocator->Free(p);
        else
            sub_000000014005F410(p, sizeof(*p));
    }
    return p;
}
