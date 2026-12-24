// The scalar deleting destructor of a 0x300-byte object: frees its three owned strings, runs the base destructor
// 0x140605B70, then frees the object (through the sized delete when flag 4 is set).
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

void sub_0000000140605B70(char* pThis);   // 0x0000000140605B70
void sub_0000000140063C80(void* pMemory, unsigned long long nSize);   // 0x0000000140063C80
// iblis: differs the sized delete: the object and its size
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

// A heap string: its storage goes back to the engine allocator unless the capacity is negative.
struct String_140CB8480
{
    char* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0x20];

    ~String_140CB8480()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_140CB8480
{
    char aBase[0x258];
    String_140CB8480 tFirst;                // 0x258
    String_140CB8480 tSecond;               // 0x290
    String_140CB8480 tThird;                // 0x2C8
};

// 0x0000000140CB8480
Object_140CB8480* sub_0000000140CB8480(Object_140CB8480* pThis, unsigned int nFlags)
{
    pThis->tThird.~String_140CB8480();
    pThis->tSecond.~String_140CB8480();
    pThis->tFirst.~String_140CB8480();
    sub_0000000140605B70(pThis->aBase);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
        {
            using Free = void (*)(void*, void*);
            void*** pAllocator = reinterpret_cast<void***>((char*)&g_0000000141998D18);
            reinterpret_cast<Free>((*pAllocator)[4])(pAllocator, pThis);
        }
        else
        {
            sub_0000000140063C80(pThis, sizeof(Object_140CB8480));
        }
    }
    return pThis;
}
