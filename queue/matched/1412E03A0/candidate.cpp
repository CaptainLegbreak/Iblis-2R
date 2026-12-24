struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Member_1412AEDC0;
struct Map_1412C28A0;
void sub_00000001412AEDC0(Member_1412AEDC0* pThis);   // 0x00000001412AEDC0
void sub_00000001412C28A0(Map_1412C28A0* pMap);   // 0x00000001412C28A0
extern const char g_000000014169E980[];   // 0x000000014169E980

struct Buffer_1412E03A0
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10 (negative: storage not owned)
    ~Buffer_1412E03A0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Member_1412AEDC0
{
    char pad[0x20];
    ~Member_1412AEDC0() { sub_00000001412AEDC0(this); }
};

struct Map_1412C28A0
{
    char pad[0x8];
    ~Map_1412C28A0() { sub_00000001412C28A0(this); }
};

struct Object_1412E03A0
{
    const void* pVtbl;                      // 0x00
    char pad08[0x18 - 0x08];
    Buffer_1412E03A0 tFirst;                // 0x18
    Member_1412AEDC0 tSecond;               // 0x30
    Buffer_1412E03A0 tThird;                // 0x50
    Map_1412C28A0 tFourth;               // 0x68
};

// Destructor: destroys the members in reverse order, then the base resets the vtable.
// 0x00000001412E03A0
void sub_00000001412E03A0(Object_1412E03A0* pThis)
{
    pThis->tFourth.~Map_1412C28A0();
    pThis->tThird.~Buffer_1412E03A0();
    pThis->tSecond.~Member_1412AEDC0();
    pThis->tFirst.~Buffer_1412E03A0();
    pThis->pVtbl = g_000000014169E980;
}
