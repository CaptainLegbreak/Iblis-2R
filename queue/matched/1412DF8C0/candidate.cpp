// Destructor: destroys the table, frees the four buffers (each through the engine allocator unless its storage is
// borrowed; the last one is also cleared), then restores the base vtable.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern char g_000000014162FB10[];   // 0x000000014162FB10

struct Table_1407DA990;
void sub_00000001412AEDC0(Table_1407DA990* pThis);   // 0x00000001412AEDC0

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Buffer_1412DF8C0
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    __forceinline ~Buffer_1412DF8C0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// The same buffer, but it forgets its storage after freeing it.
struct ClearedBuffer_1412DF8C0
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    __forceinline ~ClearedBuffer_1412DF8C0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct TableMember_1412DF8C0
{
    char aTable[0x10];

    __forceinline ~TableMember_1412DF8C0() { sub_00000001412AEDC0((Table_1407DA990*)aTable); }
};

struct Base_1412DF8C0
{
    const void* pVtbl;                      // 0x00

    __forceinline ~Base_1412DF8C0() { pVtbl = g_000000014162FB10; }
};

struct Object_1412DF8C0 : Base_1412DF8C0
{
    char unk0x08[0x28 - 0x08];
    Buffer_1412DF8C0 tBuffer28;             // 0x28
    char unk0x40[0x50 - 0x40];
    Buffer_1412DF8C0 tBuffer50;             // 0x50
    char unk0x68[0x78 - 0x68];
    Buffer_1412DF8C0 tBuffer78;             // 0x78
    char unk0x90[0xA8 - 0x90];
    ClearedBuffer_1412DF8C0 tBufferA8;      // 0xA8
    TableMember_1412DF8C0 tTableC0;         // 0xC0

    ~Object_1412DF8C0();
};

// 0x00000001412DF8C0
Object_1412DF8C0::~Object_1412DF8C0()
{
}
