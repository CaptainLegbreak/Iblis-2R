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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Array_1407ED420
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10: negative when the storage is not owned

    __forceinline ~Array_1407ED420()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Object_0000000140930360;
void sub_00000001407E4890(Object_0000000140930360* pThis);   // 0x00000001407E4890
struct Owner_1407E5200;
void sub_00000001407E5200(Owner_1407E5200* pOwner);   // 0x00000001407E5200
void sub_00000001407E4B30(void* pObject);   // 0x00000001407E4B30
void sub_00000001407E4C10(void* pObject);   // 0x00000001407E4C10
void sub_00000001407E4D70(void* pObject);   // 0x00000001407E4D70
void sub_00000001407E50B0(void* pObject);   // 0x00000001407E50B0
extern const char g_000000014166C660[];   // 0x000000014166C660
extern const char g_000000014166CAD8[];   // 0x000000014166CAD8
extern const char g_000000014166CFA8[];   // 0x000000014166CFA8

struct Control_1407ED420
{
    virtual void v0();
    virtual void v1();
    virtual void Dispose();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};
struct SharedPtr_1407ED420
{
    void* pObject;                          // 0x00
    Control_1407ED420* pControl;            // 0x08

    __forceinline ~SharedPtr_1407ED420()
    {
        Control_1407ED420* p = pControl;
        if (p && _InterlockedExchangeAdd(&p->nUses, -1) == 1)
        {
            p->Dispose();
            const long nLeft = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (nLeft - 1 == 0)
                p->DeleteThis();
        }
    }
};
template<int N, void (*pfnDestroy)(void*)> struct Part_1407ED420
{
    char a[N];

    __forceinline ~Part_1407ED420() { pfnDestroy(this); }
};
struct State_1407ED420
{
    char a[0xB0];

    __forceinline ~State_1407ED420() { sub_00000001407E4890((Object_0000000140930360*)this); }
};
struct List_1407ED420
{
    const char* pVtbl;                      // 0x00
    char unk0x08[0x28];
    Array_1407ED420 tItems;                 // 0x30

    __forceinline ~List_1407ED420() { pVtbl = g_000000014166CAD8; }
};
struct Tail_1407ED420
{
    char a[0x398];                          // 0x000
    const char* pVtbl;                      // 0x398

    __forceinline ~Tail_1407ED420()
    {
        pVtbl = g_000000014166CFA8;
        sub_00000001407E5200((Owner_1407E5200*)this);
    }
};
struct HeadBase_1407ED420
{
    char a[0x78];                           // 0x00
    const char* pVtbl;                      // 0x78

    __forceinline ~HeadBase_1407ED420()
    {
        pVtbl = g_000000014166C660;
        sub_00000001407E4D70(this);
    }
};
struct Head_1407ED420
{
    HeadBase_1407ED420 tBase;               // 0x00
    char unk0x80[0x18];
    Array_1407ED420 tItems;                 // 0x98
};
struct Object_1407ED420
{
    char unk0x0000[0x68];
    State_1407ED420 aFirst[2];              // 0x0068
    State_1407ED420 aSecond[3];             // 0x01C8
    State_1407ED420 t3D8;                   // 0x03D8
    State_1407ED420 t488;                   // 0x0488
    State_1407ED420 t538;                   // 0x0538
    Part_1407ED420<0x38, sub_00000001407E4C10> t5E8;// 0x05E8
    SharedPtr_1407ED420 t620;               // 0x0620
    Tail_1407ED420 t630;                    // 0x0630
    char unk0x09D0[0x20];
    List_1407ED420 t9F0;                    // 0x09F0
    List_1407ED420 tA38;                    // 0x0A38
    Part_1407ED420<0x4D8, sub_00000001407E50B0> tA80;// 0x0A80
    Part_1407ED420<0x40, sub_00000001407E4B30> tF58;// 0x0F58
    Head_1407ED420 tF98;                    // 0x0F98

    ~Object_1407ED420();
};

// 0x00000001407ED420
Object_1407ED420::~Object_1407ED420()
{
}
