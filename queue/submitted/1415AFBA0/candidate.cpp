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

struct Element_1400964F0;
struct Entry_1415AFBA0 { char aData[0x108]; };
void sub_00000001400964F0(Element_1400964F0* pBegin, Element_1400964F0* pEnd);   // 0x00000001400964F0
extern Buffer g_00000001419E7288;   // 0x00000001419E7288
extern Buffer g_00000001419E7270;   // 0x00000001419E7270

inline Entry_1415AFBA0* Entries_1415AFBA0() { return static_cast<Entry_1415AFBA0*>(g_00000001419E7270.pData); }

// At-exit destructors of two globals: a buffer, then an array of 0x108-byte entries.
// 0x00000001415AFBA0
void sub_00000001415AFBA0()
{
    FreeBuffer(g_00000001419E7288);
    sub_00000001400964F0(reinterpret_cast<Element_1400964F0*>(Entries_1415AFBA0()), reinterpret_cast<Element_1400964F0*>(Entries_1415AFBA0() + g_00000001419E7270.nCount));
    ReleaseBuffer(g_00000001419E7270);
}
