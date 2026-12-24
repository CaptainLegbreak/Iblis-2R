struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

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
        sub_0000000140B3AC60()->Free(pMemory);
        buffer.pData = nullptr;
    }
}

inline void FreeBuffer(Buffer& buffer)
{
    if (buffer.nCapacity >= 0)
    {
        void* pMemory = buffer.pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}

struct Element_140085EA0;
struct Entry_141521420 { char aData[0x108]; };
void sub_0000000140085EA0(Element_140085EA0* pBegin, Element_140085EA0* pEnd);   // 0x0000000140085EA0
extern Buffer g_00000001418F8228;   // 0x00000001418F8228
extern Buffer g_00000001418F8210;   // 0x00000001418F8210

inline Entry_141521420* Entries_141521420() { return static_cast<Entry_141521420*>(g_00000001418F8210.pData); }

// At-exit destructors of two globals: a buffer, then an array of 0x108-byte entries.
// 0x0000000141521420
void sub_0000000141521420()
{
    FreeBuffer(g_00000001418F8228);
    sub_0000000140085EA0(reinterpret_cast<Element_140085EA0*>(Entries_141521420()), reinterpret_cast<Element_140085EA0*>(Entries_141521420() + g_00000001418F8210.nCount));
    ReleaseBuffer(g_00000001418F8210);
}
