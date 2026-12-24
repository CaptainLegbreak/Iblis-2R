#include <new>

struct Allocator_140A24400
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

// The device as this unit calls it: a destroy method for each kind of object, and its allocator at +0x10.
struct Device_140A16060
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Destroy06(void* pObject);   // slot 6 (+0x30)
    virtual void Destroy07(void* pObject);   // slot 7 (+0x38)
    virtual void Destroy08(void* pObject);   // slot 8 (+0x40)
    virtual void Destroy09(void* pObject);   // slot 9 (+0x48)
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Destroy16(void* pObject);   // slot 22 (+0xB0)
    virtual void Destroy17(void* pObject);   // slot 23 (+0xB8)
    virtual void Destroy18(void* pObject);   // slot 24 (+0xC0)
    virtual void Destroy19(void* pObject);   // slot 25 (+0xC8)
    virtual void Slot1A();
    virtual void Destroy1B(void* pObject);   // slot 27 (+0xD8)
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Destroy1E(void* pObject);   // slot 30 (+0xF0)
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Destroy28(void* pObject);   // slot 40 (+0x140)
    virtual void Destroy29(void* pObject);   // slot 41 (+0x148)
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Destroy2E(void* pObject);   // slot 46 (+0x170)
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Slot3D();
    virtual void Slot3E();
    virtual void Slot3F();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot4A();
    virtual void Slot4B();
    virtual void Slot4C();
    virtual void Slot4D();
    virtual void Slot4E();
    virtual void Slot4F();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Destroy53(void* pObject);   // slot 83 (+0x298)
    virtual void Destroy54(void* pObject);   // slot 84 (+0x2A0)
    virtual void Destroy55(void* pObject);   // slot 85 (+0x2A8)
    virtual void Destroy56(void* pObject);   // slot 86 (+0x2B0)
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot5A();
    virtual void Destroy5B(void* pObject);   // slot 91 (+0x2D8)
    virtual void Slot5C();
    virtual void Destroy5D(void* pObject);   // slot 93 (+0x2E8)
    virtual void Slot5E();
    virtual void Destroy5F(void* pObject);   // slot 95 (+0x2F8)
    virtual void Slot60();
    virtual void Destroy61(void* pObject);   // slot 97 (+0x308)
    virtual void Slot62();
    virtual void Destroy63(void* pObject);   // slot 99 (+0x318)
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot6A();
    virtual void Slot6B();
    virtual void Slot6C();
    virtual void Slot6D();
    virtual void Slot6E();
    virtual void Slot6F();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Destroy72(void* pObject);   // slot 114 (+0x390)
    virtual void Destroy73(void* pObject);   // slot 115 (+0x398)
    virtual void Destroy74(void* pObject);   // slot 116 (+0x3A0)
    virtual void Destroy75(void* pObject);   // slot 117 (+0x3A8)
    virtual void Slot76();
    virtual void Slot77();
    virtual void Destroy78(void* pObject);   // slot 120 (+0x3C0)

    void* pUnknown08;                           // 0x08
    Allocator_140A24400* pAllocator;            // 0x10
};

// An object kind 0 owns outright (it has a virtual destructor and came from the device's allocator).
struct Owned_140A16060
{
    virtual ~Owned_140A16060();
};

// Kind 28: an object that releases its own child through its slot 2.
struct Holder_140A16060
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release(void* pChild);
};

// One deferred destruction: what kind of object, the object, and (kind 28 only) its child.
struct Item_140A16060
{
    char pad00[0x10];
    int nKind;                                  // 0x10
    union
    {
        void* pObject;                          // 0x18
        Owned_140A16060* pOwned;
        Holder_140A16060* pHolder;
    };
    void* pChild;                               // 0x20
};

struct Deleter_140A16060
{
    Device_140A16060* pDevice;                  // 0x00

    void sub_0000000140A16060(const Item_140A16060* pItem);
};

template <class T>
static inline void Delete(Allocator_140A24400* pAllocator, T* pObject)
{
    if (pObject)
    {
        pObject->~T();
        pAllocator->Free(pObject);
    }
}

// Destroys one deferred object through the device method for its kind.
// 0x0000000140A16060
void Deleter_140A16060::sub_0000000140A16060(const Item_140A16060* pItem)
{
    switch (pItem->nKind)
    {
    case 0:
        Delete(pDevice->pAllocator, pItem->pOwned);
        break;
    case 1:
        pDevice->Destroy06(pItem->pObject);
        break;
    case 2:
        pDevice->Destroy07(pItem->pObject);
        break;
    case 3:
        pDevice->Destroy09(pItem->pObject);
        break;
    case 4:
        pDevice->Destroy16(pItem->pObject);
        break;
    case 5:
        pDevice->Destroy17(pItem->pObject);
        break;
    case 6:
        pDevice->Destroy1B(pItem->pObject);
        break;
    case 8:
        pDevice->Destroy53(pItem->pObject);
        break;
    case 7:
        pDevice->Destroy18(pItem->pObject);
        break;
    case 9:
        pDevice->Destroy19(pItem->pObject);
        break;
    case 10:
        pDevice->Destroy28(pItem->pObject);
        break;
    case 11:
        pDevice->Destroy1E(pItem->pObject);
        break;
    case 12:
        pDevice->Destroy29(pItem->pObject);
        break;
    case 13:
        pDevice->Destroy2E(pItem->pObject);
        break;
    case 14:
        pDevice->Destroy5B(pItem->pObject);
        break;
    case 15:
        pDevice->Destroy54(pItem->pObject);
        break;
    case 16:
        pDevice->Destroy55(pItem->pObject);
        break;
    case 17:
        pDevice->Destroy74(pItem->pObject);
        break;
    case 18:
        pDevice->Destroy5D(pItem->pObject);
        break;
    case 19:
        pDevice->Destroy08(pItem->pObject);
        break;
    case 20:
        pDevice->Destroy75(pItem->pObject);
        break;
    case 21:
        pDevice->Destroy5F(pItem->pObject);
        break;
    case 22:
        pDevice->Destroy61(pItem->pObject);
        break;
    case 23:
        pDevice->Destroy63(pItem->pObject);
        break;
    case 24:
        pDevice->Destroy72(pItem->pObject);
        break;
    case 25:
        pDevice->Destroy73(pItem->pObject);
        break;
    case 26:
        pDevice->Destroy56(pItem->pObject);
        break;
    case 27:
        pDevice->Destroy78(pItem->pObject);
        break;
    case 28:
        pItem->pHolder->Release(pItem->pChild);
        break;
    }
}
