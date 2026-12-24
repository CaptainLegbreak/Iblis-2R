#include "D2R/Allocator.h"
#include <atomic>

// The game's shared_ptr control block.
struct RefCount_1412FF830
{
    virtual ~RefCount_1412FF830();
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
struct WeakPtr_1412FF830
{
    void* pObject;                          // 0x00
    RefCount_1412FF830* pCount;                     // 0x08

    __forceinline ~WeakPtr_1412FF830()
    {
        RefCount_1412FF830* pLast = pCount;
        if (pLast && pLast->nWeaks.fetch_sub(1) - 1 == 0)
            pLast->Delete();
    }
};
struct SharedPtr_1412FF830
{
    void* pObject;                          // 0x00
    RefCount_1412FF830* pCount;                     // 0x08

    __forceinline void Reset()
    {
        RefCount_1412FF830* pOld = pCount;
        pObject = nullptr;
        pCount = nullptr;
        if (pOld)
            pOld->Release();
    }
    __forceinline ~SharedPtr_1412FF830() { if (pCount) pCount->Release(); }
};

struct Counted_1412FF830
{
    virtual ~Counted_1412FF830();
    char unk0x08[0x10];
    int nRefs;                              // 0x18

    __forceinline void Release()
    {
        --nRefs;
        if (nRefs <= 0)
            delete this;
    }
};
struct CountedPtr_1412FF830
{
    Counted_1412FF830* p;

    __forceinline ~CountedPtr_1412FF830()
    {
        if (p)
            p->Release();
        p = nullptr;
    }
};
void sub_0000000141323A90(void* pObject);   // 0x0000000141323A90
struct Object_1407AF450;
void sub_00000001407AF450(Object_1407AF450* pObject, void* pValue);   // 0x00000001407AF450
struct Connection_1407ACB90;
void sub_00000001407ACB90(Connection_1407ACB90* pThis);   // 0x00000001407ACB90
void sub_00000001412BAC40(void* pMember);   // 0x00000001412BAC40

struct MemberA_1412FF830
{
    char data[0xA0];

    __forceinline ~MemberA_1412FF830() { sub_00000001412BAC40((void*)this); }
};
struct Base_1412FF830
{
    virtual ~Base_1412FF830() {}
};
struct Object_1412FF830 : Base_1412FF830
{
    void* p08;                              // 0x08
    MemberA_1412FF830 t010;                 // 0x10
    CountedPtr_1412FF830 t0B0;              // 0xB0
    char unk0x0b8[8];
    SharedPtr_1412FF830 tConnection;        // 0xC0

    Object_1412FF830();
    ~Object_1412FF830() override { Close(); }
    __forceinline void Close()
    {
        sub_0000000141323A90(p08);
        sub_00000001407AF450((Object_1407AF450*)tConnection.pObject, nullptr);
        sub_00000001407ACB90((Connection_1407ACB90*)tConnection.pObject);
        tConnection.Reset();
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1412FF830::Object_1412FF830() {}

// 0x00000001412FF830 thunk vdtor:Object_1412FF830
