struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Member_141335840;
struct Member_141349680;
void sub_0000000141335840(Member_141335840* pThis);   // 0x0000000141335840
void sub_0000000141349680(Member_141349680* pThis);   // 0x0000000141349680
extern const char g_000000014178BE90[];   // 0x000000014178BE90

struct Buffer_14136F0A0
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10 (negative: storage not owned)
    ~Buffer_14136F0A0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Member_141335840
{
    char pad[0x20];
    ~Member_141335840() { sub_0000000141335840(this); }
};

struct Member_141349680
{
    char pad[0x8];
    ~Member_141349680() { sub_0000000141349680(this); }
};

struct Object_14136F0A0
{
    const void* pVtbl;                      // 0x00
    char pad08[0x18 - 0x08];
    Buffer_14136F0A0 tFirst;                // 0x18
    Member_141335840 tSecond;               // 0x30
    Buffer_14136F0A0 tThird;                // 0x50
    Member_141349680 tFourth;               // 0x68
};

// Destructor: destroys the members in reverse order, then the base resets the vtable.
// 0x000000014136F0A0
void sub_000000014136F0A0(Object_14136F0A0* pThis)
{
    pThis->tFourth.~Member_141349680();
    pThis->tThird.~Buffer_14136F0A0();
    pThis->tSecond.~Member_141335840();
    pThis->tFirst.~Buffer_14136F0A0();
    pThis->pVtbl = g_000000014178BE90;
}
