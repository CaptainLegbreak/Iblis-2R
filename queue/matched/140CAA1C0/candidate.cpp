class Heap_140CAA1C0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
void sub_0000000140063C80(void* pMemory, int nSize);   // 0x0000000140063C80
// iblis: differs the definition is recovered as void(); the sized delete takes the memory and its size
struct Base_140CAA1C0
{
    char unk0x00[0x170];
    ~Base_140CAA1C0();   // 0x00000001405FEA90
};

struct Entry_140CAA1C0
{
    char a00[0x28];
    ~Entry_140CAA1C0();   // 0x000000014005CC00
};

struct Object_140CAA1C0 : Base_140CAA1C0
{
    Entry_140CAA1C0 aEntries[3];    // 0x170
};

// Scalar deleting destructor (compiler-made in the original): the implicit destructor destroys the three entries last
// to first and runs the base destructor, then frees when bit 0 of the flags is set, through the sized delete when bit
// 2 is set and the heap otherwise.
// 0x0000000140CAA1C0
void* sub_0000000140CAA1C0(Object_140CAA1C0* pObject, unsigned int nFlags)
{
    pObject->~Object_140CAA1C0();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_140CAA1C0*)((char*)&g_0000000141998D18))->Free(pObject);
        else
            sub_0000000140063C80(pObject, 0x1E8);
    }
    return pObject;
}
