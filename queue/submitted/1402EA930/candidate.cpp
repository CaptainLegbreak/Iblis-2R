struct IAllocator_415AEB00 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0

struct Buffer1402EAA90 {void* pData;long long nSize,nCapacity;};
void sub_00000001402EAA90(Buffer1402EAA90*,Buffer1402EAA90*); // 0x00000001402EAA90
struct Array_1402C4B40;
void sub_00000001402C4B40(Array_1402C4B40* pArray);   // 0x00000001402C4B40
struct Object;
void sub_00000001402C4A90(Object* self);   // 0x00000001402C4A90
struct Object_1402EACF0;
void sub_00000001402EACF0(Object_1402EACF0* pObject);   // 0x00000001402EACF0
struct Member_14006EFD0
{
    char d[8];
    ~Member_14006EFD0(); // 0x0000000140077120
};

// A buffer whose storage is freed on destruction unless the capacity is negative (not owned).
struct Buffer_1402EA930
{
    void* pData;
    long long nSize;
    long long nCapacity;
    ~Buffer_1402EA930()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
            pData = 0;
        }
    }
};

// The same, without clearing the pointer.
struct PlainBuffer_1402EA930
{
    void* pData;
    long long nSize;
    long long nCapacity;
    ~PlainBuffer_1402EA930()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct ElementArray_1402EA930
{
    Buffer1402EAA90* pData;
    unsigned long long nSize;
    long long nCapacity;
    ~ElementArray_1402EA930()
    {
        sub_00000001402EAA90(pData, pData + nSize);
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
            pData = 0;
        }
    }
};

struct MemberE8_1402EA930 { char d[0x98]; ~MemberE8_1402EA930() { sub_00000001402C4A90(reinterpret_cast<Object*>(this)); } };
struct Member180_1402EA930 { char d[0x130]; ~Member180_1402EA930() { sub_00000001402C4B40(reinterpret_cast<Array_1402C4B40*>(this)); } };
struct Member6E8_1402EA930 { char d[0x78]; ~Member6E8_1402EA930() { sub_00000001402EACF0(reinterpret_cast<Object_1402EACF0*>(this)); } };

struct Object_1402EA930
{
    char pad0[0x90];
    PlainBuffer_1402EA930 tBufferC0;        // 0x090
    char padD8[0xB8 - 0xA8];
    MemberE8_1402EA930 tMemberE8;           // 0x0B8
    Member180_1402EA930 tMember180;         // 0x150
    ElementArray_1402EA930 tElements;       // 0x280
    char pad2C8[0x6B8 - 0x298];
    Member6E8_1402EA930 tMember6E8;         // 0x6B8
    Buffer_1402EA930 tBuffer760;            // 0x730
    Buffer_1402EA930 tBuffer778;            // 0x748
    char pad790[0x980 - 0x760];
    Buffer_1402EA930 tBuffer9B0;            // 0x980
    char pad9C8[0x9C8 - 0x998];
    Member_14006EFD0 tMember9F8;            // 0x9C8
};

// Deleter: destroys the object's members and returns it to its allocator.
// 0x00000001402EA930
void sub_00000001402EA930(void* pDeleter, Object_1402EA930* pObject)
{
    if (pObject)
    {
        pObject->~Object_1402EA930();
        reinterpret_cast<IAllocator_415AEB00*>((char*)&allocator)->Free(pObject);
    }
}
