class Heap_140CBB170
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
struct Base_140CBB170
{
    char unk0x00[0x1A0];
    // 0x0000000140605B70
    ~Base_140CBB170();
};

struct Entry_140CBB170
{
    char a00[0x28];
    // 0x000000014005CC00
    ~Entry_140CBB170();
};

struct Object_140CBB170 : Base_140CBB170
{
    Entry_140CBB170 aEntries[7];    // 0x1A0
    char unk0x2B8[0x2E0 - 0x2B8];
};

// Scalar deleting destructor (compiler-made in the original): the implicit destructor destroys the seven entries last
// to first and runs the base destructor, then frees when bit 0 of the flags is set, through the sized delete when bit
// 2 is set and the heap otherwise.
// 0x0000000140CBB170
void* sub_0000000140CBB170(Object_140CBB170* pObject, unsigned int nFlags)
{
    pObject->~Object_140CBB170();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_140CBB170*)((char*)&g_0000000141998D18))->Free(pObject);
        else
            sub_0000000140063C80(pObject, 0x2E0);
    }
    return pObject;
}
