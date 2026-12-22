#include <atomic>
#include <intrin.h>
#include <intrin.h>

class RefCount_1405F2160
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;  // 0x08
    long volatile nWeaks; // 0x0C
};

struct Object_1405F2160;

// Shared pointer whose weak release is written as `n - 1 == 0`.
struct SharedPtr_1405F2160
{
    Object_1405F2160* p;
    RefCount_1405F2160* pRefCount;

    ~SharedPtr_1405F2160()
    {
        RefCount_1405F2160* pCountLocal = pRefCount;
    RefCount_1405F2160*& pCount = pCountLocal;
        if (pCount && (*(std::atomic<int>*)(&pCount->nUses)).fetch_sub(1) == 1)
        {
            pCount->Destroy();

            if (((*(std::atomic<int>*)(&pCount->nWeaks)).fetch_sub(1)) - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

// Shared pointer whose weak release compares the old count with 1.
struct SharedRef_1405F2160
{
    Object_1405F2160* p;
    RefCount_1405F2160* pRefCount;

    ~SharedRef_1405F2160()
    {
        RefCount_1405F2160* pCount = pRefCount;
        if (pCount && (*(std::atomic<int>*)(&pCount->nUses)).fetch_sub(1) == 1)
        {
            pCount->Destroy();
            if ((*(std::atomic<int>*)(&pCount->nWeaks)).fetch_sub(1) == 1)
                pCount->DeleteThis();
        }
    }
};

struct WeakRef_1405F2160
{
    Object_1405F2160* p;
    RefCount_1405F2160* pRefCount;

    ~WeakRef_1405F2160()
    {
        if (RefCount_1405F2160* pCount = pRefCount)
        {
            if ((*(std::atomic<int>*)(&pCount->nWeaks)).fetch_sub(1) == 1)
                pCount->DeleteThis();
        }
    }
};

struct Inventory;
void sub_0000000140284FD0(Inventory* self); // 0x0000000140284FD0

struct InventoryRef_1405F2160
{
    Inventory* p;
    ~InventoryRef_1405F2160()
    {
        if (p)
            sub_0000000140284FD0(p);
    }
};

struct Holder_1405F2160
{
    SharedPtr_1405F2160 tFirst;  // 0x00
    SharedRef_1405F2160 tSecond; // 0x10
    char _unk0x20[0xB0 - 0x20];
    InventoryRef_1405F2160 tInventory; // 0xB0
    WeakRef_1405F2160 tOwner;          // 0xB8

    ~Holder_1405F2160();
};

// 0x00000001405F2160
Holder_1405F2160::~Holder_1405F2160()
{
}
