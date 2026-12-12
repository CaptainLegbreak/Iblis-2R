struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

inline void ReleaseBuffer(Buffer& buffer)
{
    if (buffer.nCapacity >= 0)
    {
        void* pMemory = buffer.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        buffer.pData = nullptr;
    }
}

inline void FreeBuffer(Buffer& buffer)
{
    if (buffer.nCapacity >= 0)
    {
        void* pMemory = buffer.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}

struct sub_0000000140069E80_Slot
{
    unsigned long long nTagged;             // 0x00
};

struct Entry_00000001415D4420
{
    sub_0000000140069E80_Slot slot;         // 0x00: released by sub_140069E80
    char aRest[0x20];
};

void sub_0000000140069E80(sub_0000000140069E80_Slot* pSlot);   // 0x0000000140069E80
void sub_0000000140C84290(void* pObject);   // 0x0000000140C84290
extern Buffer g_00000001426196C8;   // 0x00000001426196C8
extern bool g_00000001426197E0;   // 0x00000001426197E0
extern Entry_00000001415D4420 g_0000000142619008[0x2B];   // 0x0000000142619008
extern char g_0000000142615198[];   // 0x0000000142615198
extern bool g_0000000142615190;   // 0x0000000142615190
extern bool g_0000000142615180;   // 0x0000000142615180
extern bool g_0000000142615170;   // 0x0000000142615170

// At-exit destructor of a global: an optional buffer, a fixed array of 43 entries in reverse, then a member.
// 0x00000001415D4420
void sub_00000001415D4420()
{
    if (g_00000001426197E0)
        FreeBuffer(g_00000001426196C8);
    g_00000001426197E0 = false;
    Entry_00000001415D4420* pEntry = g_0000000142619008 + 0x2B;
    for (unsigned long long n = 0x2B; n != 0; --n)
        sub_0000000140069E80(&(--pEntry)->slot);
    sub_0000000140C84290(g_0000000142615198);
    g_0000000142615190 = false;
    g_0000000142615180 = false;
    g_0000000142615170 = false;
}
