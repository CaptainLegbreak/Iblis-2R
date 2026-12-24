#include <atomic>
#include <intrin.h>
#include <intrin.h>

class RefCount_140583340
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;  // 0x08
    long volatile nWeaks; // 0x0C
};

struct Object_140583340;

// Shared pointer whose weak release is written as `n - 1 == 0`.
struct SharedPtr_140583340
{
    Object_140583340* p;
    RefCount_140583340* pRefCount;

    ~SharedPtr_140583340()
    {
        RefCount_140583340* pCountLocal = pRefCount;
    RefCount_140583340*& pCount = pCountLocal;
        if (pCount && (*(std::atomic<int>*)(&pCount->nUses)).fetch_sub(1) == 1)
        {
            pCount->Destroy();

            if (((*(std::atomic<int>*)(&pCount->nWeaks)).fetch_sub(1)) - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

// Shared pointer whose weak release compares the old count with 1.
struct SharedRef_140583340
{
    Object_140583340* p;
    RefCount_140583340* pRefCount;

    ~SharedRef_140583340()
    {
        RefCount_140583340* pCount = pRefCount;
        if (pCount && (*(std::atomic<int>*)(&pCount->nUses)).fetch_sub(1) == 1)
        {
            pCount->Destroy();
            if ((*(std::atomic<int>*)(&pCount->nWeaks)).fetch_sub(1) == 1)
                pCount->DeleteThis();
        }
    }
};

struct WeakRef_140583340
{
    Object_140583340* p;
    RefCount_140583340* pRefCount;

    ~WeakRef_140583340()
    {
        if (RefCount_140583340* pCount = pRefCount)
        {
            if ((*(std::atomic<int>*)(&pCount->nWeaks)).fetch_sub(1) == 1)
                pCount->DeleteThis();
        }
    }
};

struct Inventory;
void sub_000000014023DFE0(Inventory* self); // 0x000000014023DFE0

struct InventoryRef_140583340
{
    Inventory* p;
    ~InventoryRef_140583340()
    {
        if (p)
            sub_000000014023DFE0(p);
    }
};

struct Holder_140583340
{
    SharedPtr_140583340 tFirst;  // 0x00
    SharedRef_140583340 tSecond; // 0x10
    char _unk0x20[0xB0 - 0x20];
    InventoryRef_140583340 tInventory; // 0xB0
    WeakRef_140583340 tOwner;          // 0xB8

    ~Holder_140583340();
};

// 0x0000000140583340
Holder_140583340::~Holder_140583340()
{
}
