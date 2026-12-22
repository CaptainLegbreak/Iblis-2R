#include "D2R/Allocator.h"
#include <atomic>

// The game's shared_ptr control block.
struct RefCount_14138E730
{
    virtual ~RefCount_14138E730();
    virtual void Vf1();
    virtual void Destroy();                 // slot 2: destroys the object
    virtual void Delete();                  // slot 3: deletes this block
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C

    __forceinline void Release()
    {
        if (nUses.fetch_sub(1) == 1)
        {
            Destroy();
            if (nWeaks.fetch_sub(1) - 1 == 0)
                Delete();
        }
    }
};
struct WeakPtr_14138E730
{
    void* pObject;                          // 0x00
    RefCount_14138E730* pCount;                     // 0x08

    __forceinline ~WeakPtr_14138E730()
    {
        RefCount_14138E730* pLast = pCount;
        if (pLast && pLast->nWeaks.fetch_sub(1) - 1 == 0)
            pLast->Delete();
    }
};
struct SharedPtr_14138E730
{
    void* pObject;                          // 0x00
    RefCount_14138E730* pCount;                     // 0x08

    __forceinline void Reset()
    {
        RefCount_14138E730* pOld = pCount;
        pObject = nullptr;
        pCount = nullptr;
        if (pOld)
            pOld->Release();
    }
    __forceinline ~SharedPtr_14138E730() { if (pCount) pCount->Release(); }
};

struct Counted_14138E730
{
    virtual ~Counted_14138E730();
    char unk0x08[0x10];
    int nRefs;                              // 0x18

    __forceinline void Release()
    {
        --nRefs;
        if (nRefs <= 0)
            delete this;
    }
};
struct CountedPtr_14138E730
{
    Counted_14138E730* p;

    __forceinline ~CountedPtr_14138E730()
    {
        if (p)
            p->Release();
        p = nullptr;
    }
};
void sub_00000001413B1E00(void* pObject);   // 0x00000001413B1E00
struct Object_140820570;
void sub_0000000140820570(Object_140820570* pObject, void* pValue);   // 0x0000000140820570
struct Connection_14081DCB0;
void sub_000000014081DCB0(Connection_14081DCB0* pThis);   // 0x000000014081DCB0
void sub_00000001413416E0(void* pMember);   // 0x00000001413416E0

struct MemberA_14138E730
{
    char data[0xA0];

    __forceinline ~MemberA_14138E730() { sub_00000001413416E0((void*)this); }
};
struct Base_14138E730
{
    virtual ~Base_14138E730() {}
};
struct Object_14138E730 : Base_14138E730
{
    void* p08;                              // 0x08
    MemberA_14138E730 t010;                 // 0x10
    CountedPtr_14138E730 t0B0;              // 0xB0
    char unk0x0b8[8];
    SharedPtr_14138E730 tConnection;        // 0xC0

    Object_14138E730();
    ~Object_14138E730() override { Close(); }
    __forceinline void Close()
    {
        sub_00000001413B1E00(p08);
        sub_0000000140820570((Object_140820570*)tConnection.pObject, nullptr);
        sub_000000014081DCB0((Connection_14081DCB0*)tConnection.pObject);
        tConnection.Reset();
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_14138E730::Object_14138E730() {}

// 0x000000014138E730 thunk vdtor:Object_14138E730
