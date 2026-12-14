typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};

extern long volatile g_0000000141D0B0CC;   // 0x0000000141D0B0CC

// A 0x68-byte record with a process-wide serial number; every other field starts at zero.
struct Record_140A369E0
{
    int nSerial = _InterlockedIncrement(&g_0000000141D0B0CC);   // 0x00
    int nUnk04;                                                  // 0x04
    long long nUnk08 = 0;                                        // 0x08
    long long nUnk10 = 0;                                        // 0x10
    int nUnk18;                                                  // 0x18
    int nUnk1C = 0;                                              // 0x1C
    int nUnk20 = 0;                                              // 0x20
    int nUnk24;                                                  // 0x24
    long long nUnk28 = 0;                                        // 0x28
    long long nUnk30 = 0;                                        // 0x30
    long long nUnk38 = 0;                                        // 0x38
    long long nUnk40 = 0;                                        // 0x40
    void* pUnk48 = nullptr;                                      // 0x48
    long long nUnk50 = 0;                                        // 0x50
    long long nUnk58 = 0;                                        // 0x58
    long long nUnk60 = 0;                                        // 0x60
};

// Allocates a record from pAllocator (8-byte aligned) and constructs it.
// 0x0000000140A369E0
Record_140A369E0* sub_0000000140A369E0(IAllocator* pAllocator)
{
    return new (pAllocator->Allocate(sizeof(Record_140A369E0), 8)) Record_140A369E0();
}
