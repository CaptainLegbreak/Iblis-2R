// 0x00000001400662E0  lane 2r-djd1
// Makes sure a function-local buffer holder exists (it gives its buffer back to the allocator at exit), then yields
// the thread for a millisecond.
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long nMilliseconds);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Holder_1400662E0
{
    void* pBuffer;

    Holder_1400662E0() : pBuffer(nullptr) {}
    ~Holder_1400662E0()
    {
        if (pBuffer)
            sub_0000000140BB4BD0()->Free(pBuffer);
    }
};

// 0x00000001400662E0
void sub_00000001400662E0()
{
    static Holder_1400662E0 s_tHolder;
    Sleep(1);
}
