struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

class Heap_1401AF260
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
void sub_00000001405F4490(char* pThis);   // 0x00000001405F4490
// iblis: differs this caller passes only the object; the other declarations list registers the destructor never reads

struct Base_1405FEA90
{
    char unk0x00[0x168];
    // 0x00000001405FEA90
    ~Base_1405FEA90();
};

// A string with a 16-byte inline buffer; the capacity's top bit marks storage it doesn't own.
struct String_1401AF260
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aInline[0x10];             // 0x18

    ~String_1401AF260()
    {
        if ((nCapacity & 0x8000000000000000ULL) == 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Member_1401AF260
{
    char aData[0x30];

    ~Member_1401AF260() { sub_00000001405F4490(aData); }
};

struct Object_1401AF260 : Base_1405FEA90
{
    String_1401AF260 tName;         // 0x168
    char aUnknown190[0x60];
    Member_1401AF260 tMember;       // 0x1F0
};

// Scalar deleting destructor (compiler-made in the original): the implicit destructor destroys the member at +0x1F0,
// frees the name's heap buffer and runs the base destructor, then frees when bit 0 of the flags is set, through the
// sized delete when bit 2 is set and the heap otherwise.
// 0x00000001401AF260
void* sub_00000001401AF260(Object_1401AF260* pObject, unsigned int nFlags)
{
    pObject->~Object_1401AF260();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_1401AF260*)((char*)&g_0000000141998D18))->Free(pObject);
        else
            sub_0000000140063C80(pObject, 0x220);
    }
    return pObject;
}
