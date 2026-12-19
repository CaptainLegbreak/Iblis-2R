// Ported by tools/clone_port.py from the verified 0x0000000141280C10 (sub_0000000141280C10): the same code once relocations are masked.
// 0x0000000141280C10: allocates and default-constructs a small generated message (0x28 bytes).

extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

extern void* g_00000001417F0CD0[];   // 0x00000001417F0CD0
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)
void sub_0000000140713320();   // 0x0000000140713320
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

struct Message_141280C10
{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    void* pOneof;                           // 0x18
    int nOneofCase;                         // 0x20

    Message_141280C10() : pVtbl(g_00000001417F0CD0), pMetadata(0)
    {
        sub_0000000140713320();
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        nOneofCase = 0;
    }
};

// 0x00000001412A3D10
Message_141280C10* sub_00000001412A3D10()
{
    return new (GetAllocator()->Alloc(0x28, 0x10)) Message_141280C10();
}
