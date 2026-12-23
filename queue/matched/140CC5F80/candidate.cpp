struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

void sub_000000014005F410(void*, int);   // 0x000000014005F410
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers
struct IAllocator_00000001415B6610
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
// iblis: differs the allocator object is called through its vtable here; char[] elsewhere only takes its address

struct Owner_1401C8C90;
void sub_00000001401C8B20(Owner_1401C8C90* pObject);   // 0x00000001401C8B20

extern void* g_0000000141796620[];   // 0x0000000141796620
extern void* g_0000000141795828[];   // 0x0000000141795828

// An inline-buffer string member.
struct SmallString_140CC5F80
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;                    // negative: inline storage
    char aInline[16];

    ~SmallString_140CC5F80()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct Base_140CC5F80
{
    const void* pVtbl;                      // 0x00
    char unk008[0xA90 - 0x8];

    ~Base_140CC5F80()
    {
        sub_00000001401C8B20(reinterpret_cast<Owner_1401C8C90*>(this));
    }
};

struct Middle_140CC5F80 : Base_140CC5F80
{
    SmallString_140CC5F80 tFirst;           // 0xA90

    ~Middle_140CC5F80()
    {
        pVtbl = g_0000000141795828;
    }
};

struct Object_140CC5F80 : Middle_140CC5F80
{
    char unkAB8[0xAD0 - 0xAB8];
    SmallString_140CC5F80 tSecond;          // 0xAD0

    ~Object_140CC5F80()
    {
        pVtbl = g_0000000141796620;
    }
};

// Deleting destructor: destroys the object (its two strings and the bases), then frees it if asked.
// 0x0000000140CC5F80
Object_140CC5F80* sub_0000000140CC5F80(Object_140CC5F80* pThis, unsigned int nFlags)
{
    pThis->~Object_140CC5F80();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((IAllocator_00000001415B6610*)g_0000000141A87F18)->Free(pThis);
        else
            sub_000000014005F410(pThis, 0xB10);
    }
    return pThis;
}
