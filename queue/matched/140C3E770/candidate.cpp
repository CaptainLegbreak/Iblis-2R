class Heap_140C3E770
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
struct Base_1405FEA90
{
    char unk0x00[0x168];
    // 0x00000001405FEA90
    ~Base_1405FEA90();
};

struct Entry_140C3E880
{
    char a00[0x510];
    // 0x0000000140C3E880
    ~Entry_140C3E880();
};

struct Object_140C3E770 : Base_1405FEA90
{
    Entry_140C3E880 aEntries[4];    // 0x168
    char unk0x15A8[0x15E8 - 0x15A8];
};

// Scalar deleting destructor (compiler-made in the original): the implicit destructor destroys the four entries last
// to first and runs the base destructor, then frees when bit 0 of the flags is set, through the sized delete when bit
// 2 is set and the heap otherwise.
// 0x0000000140C3E770
void* sub_0000000140C3E770(Object_140C3E770* pObject, unsigned int nFlags)
{
    pObject->~Object_140C3E770();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_140C3E770*)((char*)&g_0000000141998D18))->Free(pObject);
        else
            sub_0000000140063C80(pObject, 0x15E8);
    }
    return pObject;
}
