struct Allocator_140653D10
{
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void Free(void*) = 0;
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_0000000141659968[]; // 0x141659968
struct sub_0000000140186690_Obj;
void sub_0000000140186690(sub_0000000140186690_Obj*); // 0x140186690
void sub_0000000140655300(void*); // 0x140655300
struct EntryArray_1406556A0;
void sub_00000001406556A0(EntryArray_1406556A0*); // 0x1406556A0
void sub_0000000140063C80(void*, size_t); // 0x140063C80
// iblis: differs the verified tree declares this as a no-argument ret stub; this call passes the object and size as the original does
struct Object_00000001405F7690;
void sub_00000001405F7690(Object_00000001405F7690*); // 0x1405F7690
// iblis: differs the verified tree declares this as ~Object_00000001405F7690; the call is the same base teardown
// iblis: differs This caller supplies the object and allocation size.
struct Object_140653D10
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

// 0x0000000140653D10
Object_140653D10* sub_0000000140653D10(Object_140653D10* p, unsigned flags)
{
    auto allocator = reinterpret_cast<Allocator_140653D10*>((char*)&g_0000000141998D18);
    p->vtable = g_0000000141659968;
    if (p->bAt90)
        sub_0000000140655300(p);
    sub_0000000140186690(reinterpret_cast<sub_0000000140186690_Obj*>(p->member330));
    sub_0000000140186690(reinterpret_cast<sub_0000000140186690_Obj*>(p->member100));
    if (void* pData = p->pAtE8)
        allocator->Free(pData);
    sub_00000001406556A0(reinterpret_cast<EntryArray_1406556A0*>(p->memberC0));
    p->bAtB0 = 0;
    p->bAtA0 = 0;
    sub_00000001405F7690(reinterpret_cast<Object_00000001405F7690*>(p));
    if (flags & 1)
    {
        if (!(flags & 4))
            allocator->Free(p);
        else
            sub_0000000140063C80(p, sizeof(*p));
    }
    return p;
}
