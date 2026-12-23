// The scalar deleting destructor of a 0x300-byte object: frees its three owned strings, runs the base destructor
// 0x140675420, then frees the object (through the sized delete when flag 4 is set).
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

void sub_0000000140675420(char* pThis);   // 0x0000000140675420
void sub_000000014005F410(void* pMemory, unsigned long long nSize);   // 0x000000014005F410
// iblis: differs the sized delete: the object and its size
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

// A heap string: its storage goes back to the engine allocator unless the capacity is negative.
struct String_140D3B890
{
    char* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0x20];

    ~String_140D3B890()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_140D3B890
{
    char aBase[0x258];
    String_140D3B890 tFirst;                // 0x258
    String_140D3B890 tSecond;               // 0x290
    String_140D3B890 tThird;                // 0x2C8
};

// 0x0000000140D3B890
Object_140D3B890* sub_0000000140D3B890(Object_140D3B890* pThis, unsigned int nFlags)
{
    pThis->tThird.~String_140D3B890();
    pThis->tSecond.~String_140D3B890();
    pThis->tFirst.~String_140D3B890();
    sub_0000000140675420(pThis->aBase);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
        {
            using Free = void (*)(void*, void*);
            void*** pAllocator = reinterpret_cast<void***>((char*)&g_0000000141A87F18);
            reinterpret_cast<Free>((*pAllocator)[4])(pAllocator, pThis);
        }
        else
        {
            sub_000000014005F410(pThis, sizeof(Object_140D3B890));
        }
    }
    return pThis;
}
