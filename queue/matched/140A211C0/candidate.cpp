#include <new>

struct Allocator_140A24400
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct ErrorInfo_0000000140A2D530
{
    unsigned char nKind;                        // 0x00
    unsigned char nFlag;                        // 0x01
    int nValue;                                 // 0x04

    ErrorInfo_0000000140A2D530() {}
    ErrorInfo_0000000140A2D530(unsigned char k, unsigned char f, int n) : nKind(k), nFlag(f), nValue(n) {}
};

struct Device_0000000140A2D530;

// The description this creator takes; +0x58 names its kind (0x148 here).
struct Desc_140A211C0
{
    char pad00[0x58];
    int nKind;                                  // 0x58
};

struct Element_140A211C0
{
    char pad00[0xC0];
};
struct Slot_140A211C0
{
    char pad00[0xB8];
};

// The 0xD48-byte object made here: built by 0x140A21450, set up by 0x140A21910, destroyed through its virtual
// destructor.
struct Object_140A211C0
{
    Object_140A211C0(Device_0000000140A2D530* pDevice, const Desc_140A211C0* pDesc, void* pExtra);   // 0x0000000140A21450
    virtual ~Object_140A211C0();
    ErrorInfo_0000000140A2D530 sub_0000000140A21910(const Desc_140A211C0* pDesc, void* pExtra, void* pOptions);   // 0x0000000140A21910

    char pad08[0x2A0 - 0x08];
    Element_140A211C0* pElements;               // 0x2A0
    Slot_140A211C0* pSlotsA;                    // 0x2A8
    Slot_140A211C0* pSlotsB;                    // 0x2B0
    unsigned int nElements;                     // 0x2B8
    unsigned int nSlotsA;                       // 0x2BC
    unsigned int nSlotsB;                       // 0x2C0
    char pad2C4[0xD48 - 0x2C4];
};

// What the caller gets back: the object and pointers to each of its parts.
struct Handles_140A211C0
{
    Object_140A211C0* pObject;                  // 0x00
    Element_140A211C0* apElements[8];           // 0x08
    Slot_140A211C0* apSlotsA[8];                // 0x48
    Slot_140A211C0* apSlotsB[8];                // 0x88
};

struct Device_0000000140A2D530
{
    char pad00[0x10];
    Allocator_140A24400* pAllocator;            // 0x10

    ErrorInfo_0000000140A2D530 sub_0000000140A211C0(const Desc_140A211C0* pDesc, void* pExtra, Handles_140A211C0* pHandles, void* pOptions);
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

// Calls back when the scope is left, unless dismissed.
template <class F> struct Guard_140A24400
{
    F tFunc;
    bool bActive;

    Guard_140A24400(F f) : tFunc(f), bActive(true) {}
    ~Guard_140A24400()
    {
        if (bActive)
            tFunc();
    }
    void Dismiss() { bActive = false; }
};

// 0x0000000140A211C0
ErrorInfo_0000000140A2D530 Device_0000000140A2D530::sub_0000000140A211C0(const Desc_140A211C0* pDesc, void* pExtra, Handles_140A211C0* pHandles, void* pOptions)
{
    if (pDesc->nKind != 0x148)
        return ErrorInfo_0000000140A2D530(1, 0, 0);
    Object_140A211C0* pObject = new (pAllocator->Allocate(sizeof(Object_140A211C0), 8)) Object_140A211C0(this, pDesc, pExtra);
    auto tClean = [&] { Delete(pAllocator, pObject); };
    Guard_140A24400<decltype(tClean)> tGuard(tClean);
    ErrorInfo_0000000140A2D530 tInfo = pObject->sub_0000000140A21910(pDesc, pExtra, pOptions);
    if (tInfo.nKind)
        return tInfo;
    pHandles->pObject = pObject;
    for (unsigned int i = 0; i < pObject->nElements; ++i)
        pHandles->apElements[i] = &pObject->pElements[i];
    for (unsigned int i = 0; i < pObject->nSlotsA; ++i)
        pHandles->apSlotsA[i] = &pObject->pSlotsA[i];
    for (unsigned int i = 0; i < pObject->nSlotsB; ++i)
        pHandles->apSlotsB[i] = &pObject->pSlotsB[i];
    tGuard.Dismiss();
    return ErrorInfo_0000000140A2D530(0, 0, 0);
}
