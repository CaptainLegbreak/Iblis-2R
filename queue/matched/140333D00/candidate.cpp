struct IAllocator_415AEB00 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100

struct Buffer140333E60 {void* pData;long long nSize,nCapacity;};
void sub_0000000140333E60(Buffer140333E60*,Buffer140333E60*); // 0x0000000140333E60
struct Array_14030DBB0;
void sub_000000014030DBB0(Array_14030DBB0* pArray);   // 0x000000014030DBB0
struct Object;
void sub_000000014030DB00(Object* self);   // 0x000000014030DB00
struct Object_1403340C0;
void sub_00000001403340C0(Object_1403340C0* pObject);   // 0x00000001403340C0
struct Member_140079D20
{
    char d[8];
    ~Member_140079D20(); // 0x0000000140085E30
};

// A buffer whose storage is freed on destruction unless the capacity is negative (not owned).
struct Buffer_140333D00
{
    void* pData;
    long long nSize;
    long long nCapacity;
    ~Buffer_140333D00()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
            pData = 0;
        }
    }
};

// The same, without clearing the pointer.
struct PlainBuffer_140333D00
{
    void* pData;
    long long nSize;
    long long nCapacity;
    ~PlainBuffer_140333D00()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct ElementArray_140333D00
{
    Buffer140333E60* pData;
    unsigned long long nSize;
    long long nCapacity;
    ~ElementArray_140333D00()
    {
        sub_0000000140333E60(pData, pData + nSize);
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
            pData = 0;
        }
    }
};

struct MemberE8_140333D00 { char d[0x98]; ~MemberE8_140333D00() { sub_000000014030DB00(reinterpret_cast<Object*>(this)); } };
struct Member180_140333D00 { char d[0x130]; ~Member180_140333D00() { sub_000000014030DBB0(reinterpret_cast<Array_14030DBB0*>(this)); } };
struct Member6E8_140333D00 { char d[0x78]; ~Member6E8_140333D00() { sub_00000001403340C0(reinterpret_cast<Object_1403340C0*>(this)); } };

struct Object_140333D00
{
    char pad0[0xC0];
    PlainBuffer_140333D00 tBufferC0;        // 0x0C0
    char padD8[0xE8 - 0xD8];
    MemberE8_140333D00 tMemberE8;           // 0x0E8
    Member180_140333D00 tMember180;         // 0x180
    ElementArray_140333D00 tElements;       // 0x2B0
    char pad2C8[0x6E8 - 0x2C8];
    Member6E8_140333D00 tMember6E8;         // 0x6E8
    Buffer_140333D00 tBuffer760;            // 0x760
    Buffer_140333D00 tBuffer778;            // 0x778
    char pad790[0x9B0 - 0x790];
    Buffer_140333D00 tBuffer9B0;            // 0x9B0
    char pad9C8[0x9F8 - 0x9C8];
    Member_140079D20 tMember9F8;            // 0x9F8
};

// Deleter: destroys the object's members and returns it to its allocator.
// 0x0000000140333D00
void sub_0000000140333D00(void* pDeleter, Object_140333D00* pObject)
{
    if (pObject)
    {
        pObject->~Object_140333D00();
        reinterpret_cast<IAllocator_415AEB00*>((char*)&allocator)->Free(pObject);
    }
}
