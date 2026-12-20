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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern const char g_000000014171B3F0[];   // 0x000000014171B3F0

struct Table_14084BAD0;
void sub_0000000141335840(Table_14084BAD0* pThis);   // 0x0000000141335840

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Buffer_14136E610
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    __forceinline ~Buffer_14136E610()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// The same buffer, but it forgets its storage after freeing it.
struct ClearedBuffer_14136E610
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    __forceinline ~ClearedBuffer_14136E610()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct TableMember_14136E610
{
    char aTable[0x10];

    __forceinline ~TableMember_14136E610() { sub_0000000141335840((Table_14084BAD0*)aTable); }
};

struct Base_14136E610
{
    const void* pVtbl;                      // 0x00

    __forceinline ~Base_14136E610() { pVtbl = g_000000014171B3F0; }
};

struct Object_14136E610 : Base_14136E610
{
    char unk0x08[0x28 - 0x08];
    Buffer_14136E610 tBuffer28;             // 0x28
    char unk0x40[0x50 - 0x40];
    Buffer_14136E610 tBuffer50;             // 0x50
    char unk0x68[0x78 - 0x68];
    Buffer_14136E610 tBuffer78;             // 0x78
    char unk0x90[0xA8 - 0x90];
    ClearedBuffer_14136E610 tBufferA8;      // 0xA8
    TableMember_14136E610 tTableC0;         // 0xC0

    ~Object_14136E610();
};

// 0x000000014136E610
Object_14136E610::~Object_14136E610()
{
}
