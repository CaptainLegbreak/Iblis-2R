// Destroys a large widget object: its parts in reverse order, last its six states.
#include <intrin.h>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Array_14085E670
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10: negative when the storage is not owned

    __forceinline ~Array_14085E670()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Object_00000001409A2FA0;
void sub_0000000140855A40(Object_00000001409A2FA0* pThis);   // 0x0000000140855A40
struct Owner_1408563B0;
void sub_00000001408563B0(Owner_1408563B0* pOwner);   // 0x00000001408563B0
void sub_0000000140855CE0(void* pObject);   // 0x0000000140855CE0
void sub_0000000140855DC0(void* pObject);   // 0x0000000140855DC0
void sub_0000000140855F20(void* pObject);   // 0x0000000140855F20
void sub_0000000140856260(void* pObject);   // 0x0000000140856260
extern const char g_0000000141759850[];   // 0x0000000141759850
extern const char g_0000000141759CA8[];   // 0x0000000141759CA8
extern const char g_000000014175A120[];   // 0x000000014175A120

struct Control_14085E670
{
    virtual void v0();
    virtual void v1();
    virtual void Dispose();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};
struct SharedPtr_14085E670
{
    void* pObject;                          // 0x00
    Control_14085E670* pControl;            // 0x08

    __forceinline ~SharedPtr_14085E670()
    {
        Control_14085E670* p = pControl;
        if (p && _InterlockedExchangeAdd(&p->nUses, -1) == 1)
        {
            p->Dispose();
            const long nLeft = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (nLeft - 1 == 0)
                p->DeleteThis();
        }
    }
};
template<int N, void (*pfnDestroy)(void*)> struct Part_14085E670
{
    char a[N];

    __forceinline ~Part_14085E670() { pfnDestroy(this); }
};
struct State_14085E670
{
    char a[0xB0];

    __forceinline ~State_14085E670() { sub_0000000140855A40((Object_00000001409A2FA0*)this); }
};
struct List_14085E670
{
    const char* pVtbl;                      // 0x00
    char unk0x08[0x28];
    Array_14085E670 tItems;                 // 0x30

    __forceinline ~List_14085E670() { pVtbl = g_0000000141759CA8; }
};
struct Tail_14085E670
{
    char a[0x398];                          // 0x000
    const char* pVtbl;                      // 0x398

    __forceinline ~Tail_14085E670()
    {
        pVtbl = g_000000014175A120;
        sub_00000001408563B0((Owner_1408563B0*)this);
    }
};
struct HeadBase_14085E670
{
    char a[0x78];                           // 0x00
    const char* pVtbl;                      // 0x78

    __forceinline ~HeadBase_14085E670()
    {
        pVtbl = g_0000000141759850;
        sub_0000000140855F20(this);
    }
};
struct Head_14085E670
{
    HeadBase_14085E670 tBase;               // 0x00
    char unk0x80[0x18];
    Array_14085E670 tItems;                 // 0x98
};
struct Object_14085E670
{
    char unk0x0000[0x68];
    State_14085E670 aFirst[2];              // 0x0068
    State_14085E670 aSecond[3];             // 0x01C8
    State_14085E670 t3D8;                   // 0x03D8
    State_14085E670 t488;                   // 0x0488
    State_14085E670 t538;                   // 0x0538
    Part_14085E670<0x38, sub_0000000140855DC0> t5E8;// 0x05E8
    SharedPtr_14085E670 t620;               // 0x0620
    Tail_14085E670 t630;                    // 0x0630
    char unk0x09D0[0x20];
    List_14085E670 t9F0;                    // 0x09F0
    List_14085E670 tA38;                    // 0x0A38
    Part_14085E670<0x4D8, sub_0000000140856260> tA80;// 0x0A80
    Part_14085E670<0x40, sub_0000000140855CE0> tF58;// 0x0F58
    Head_14085E670 tF98;                    // 0x0F98

    ~Object_14085E670();
};

// 0x000000014085E670
Object_14085E670::~Object_14085E670()
{
}
