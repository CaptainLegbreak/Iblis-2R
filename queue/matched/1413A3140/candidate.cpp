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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Buffer_1413A3140
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    __forceinline ~Buffer_1413A3140()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Map_140095510;
void sub_0000000140095510(Map_140095510* pMap);   // 0x0000000140095510
struct Array_14005CC30;
void sub_000000014005CC30(Array_14005CC30* pArray);   // 0x000000014005CC30

struct MapMember_1413A3140
{
    char aMap[0x20];

    __forceinline ~MapMember_1413A3140() { sub_0000000140095510((Map_140095510*)aMap); }
};

struct ArrayMember_1413A3140
{
    char aArray[0x18];

    __forceinline ~ArrayMember_1413A3140() { sub_000000014005CC30((Array_14005CC30*)aArray); }
};

struct Object_1413A3140
{
    Buffer_1413A3140 tBuffer00;             // 0x00
    char unk0x18[0x28 - 0x18];
    Buffer_1413A3140 tBuffer28;             // 0x28
    char unk0x40[0x50 - 0x40];
    Buffer_1413A3140 tBuffer50;             // 0x50
    char unk0x68[0x80 - 0x68];
    Buffer_1413A3140 tBuffer80;             // 0x80
    char unk0x98[0xB0 - 0x98];
    MapMember_1413A3140 tMapB0;             // 0xB0
    MapMember_1413A3140 tMapD0;             // 0xD0
    ArrayMember_1413A3140 tArrayF0;         // 0xF0

    ~Object_1413A3140();
};

// 0x00000001413A3140
Object_1413A3140::~Object_1413A3140()
{
}
