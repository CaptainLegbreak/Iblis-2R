// Destructor: destroys the entry array, the two hash maps and the four buffers (each freed through the engine
// allocator unless its storage is borrowed).
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Buffer_141314400
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    __forceinline ~Buffer_141314400()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Map_140084B00;
void sub_0000000140084B00(Map_140084B00* pMap);   // 0x0000000140084B00
struct Array_14005CC40;
void sub_000000014005CC40(Array_14005CC40* pArray);   // 0x000000014005CC40

struct MapMember_141314400
{
    char aMap[0x20];

    __forceinline ~MapMember_141314400() { sub_0000000140084B00((Map_140084B00*)aMap); }
};

struct ArrayMember_141314400
{
    char aArray[0x18];

    __forceinline ~ArrayMember_141314400() { sub_000000014005CC40((Array_14005CC40*)aArray); }
};

struct Object_141314400
{
    Buffer_141314400 tBuffer00;             // 0x00
    char unk0x18[0x28 - 0x18];
    Buffer_141314400 tBuffer28;             // 0x28
    char unk0x40[0x50 - 0x40];
    Buffer_141314400 tBuffer50;             // 0x50
    char unk0x68[0x80 - 0x68];
    Buffer_141314400 tBuffer80;             // 0x80
    char unk0x98[0xB0 - 0x98];
    MapMember_141314400 tMapB0;             // 0xB0
    MapMember_141314400 tMapD0;             // 0xD0
    ArrayMember_141314400 tArrayF0;         // 0xF0

    ~Object_141314400();
};

// 0x0000000141314400
Object_141314400::~Object_141314400()
{
}
