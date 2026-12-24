#include <new>

struct Allocator_1409B17F0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct ErrorInfo_00000001409BA920
{
    unsigned char nKind;                        // 0x00
    unsigned char nFlag;                        // 0x01
    int nValue;                                 // 0x04

    ErrorInfo_00000001409BA920() {}
    ErrorInfo_00000001409BA920(unsigned char k, unsigned char f, int n) : nKind(k), nFlag(f), nValue(n) {}
};

struct Device_00000001409BA920;

// The description this creator takes; +0x58 names its kind (0x148 here).
struct Desc_1409AE5B0
{
    char pad00[0x58];
    int nKind;                                  // 0x58
};

struct Element_1409AE5B0
{
    char pad00[0xC0];
};
struct Slot_1409AE5B0
{
    char pad00[0xB8];
};

// The 0xD48-byte object made here: built by 0x1409AE840, set up by 0x1409AED00, destroyed through its virtual
// destructor.
struct Object_1409AE5B0
{
    Object_1409AE5B0(Device_00000001409BA920* pDevice, const Desc_1409AE5B0* pDesc, void* pExtra);   // 0x00000001409AE840
    virtual ~Object_1409AE5B0();
    ErrorInfo_00000001409BA920 sub_00000001409AED00(const Desc_1409AE5B0* pDesc, void* pExtra, void* pOptions);   // 0x00000001409AED00

    char pad08[0x2A0 - 0x08];
    Element_1409AE5B0* pElements;               // 0x2A0
    Slot_1409AE5B0* pSlotsA;                    // 0x2A8
    Slot_1409AE5B0* pSlotsB;                    // 0x2B0
    unsigned int nElements;                     // 0x2B8
    unsigned int nSlotsA;                       // 0x2BC
    unsigned int nSlotsB;                       // 0x2C0
    char pad2C4[0xD48 - 0x2C4];
};

// What the caller gets back: the object and pointers to each of its parts.
struct Handles_1409AE5B0
{
    Object_1409AE5B0* pObject;                  // 0x00
    Element_1409AE5B0* apElements[8];           // 0x08
    Slot_1409AE5B0* apSlotsA[8];                // 0x48
    Slot_1409AE5B0* apSlotsB[8];                // 0x88
};

struct Device_00000001409BA920
{
    char pad00[0x10];
    Allocator_1409B17F0* pAllocator;            // 0x10

    ErrorInfo_00000001409BA920 sub_00000001409AE5B0(const Desc_1409AE5B0* pDesc, void* pExtra, Handles_1409AE5B0* pHandles, void* pOptions);
};

template <class T>
static inline void Delete(Allocator_1409B17F0* pAllocator, T* pObject)
{
    if (pObject)
    {
        pObject->~T();
        pAllocator->Free(pObject);
    }
}

// Calls back when the scope is left, unless dismissed.
template <class F> struct Guard_1409B17F0
{
    F tFunc;
    bool bActive;

    Guard_1409B17F0(F f) : tFunc(f), bActive(true) {}
    ~Guard_1409B17F0()
    {
        if (bActive)
            tFunc();
    }
    void Dismiss() { bActive = false; }
};

// 0x00000001409AE5B0
ErrorInfo_00000001409BA920 Device_00000001409BA920::sub_00000001409AE5B0(const Desc_1409AE5B0* pDesc, void* pExtra, Handles_1409AE5B0* pHandles, void* pOptions)
{
    if (pDesc->nKind != 0x148)
        return ErrorInfo_00000001409BA920(1, 0, 0);
    Object_1409AE5B0* pObject = new (pAllocator->Allocate(sizeof(Object_1409AE5B0), 8)) Object_1409AE5B0(this, pDesc, pExtra);
    auto tClean = [&] { Delete(pAllocator, pObject); };
    Guard_1409B17F0<decltype(tClean)> tGuard(tClean);
    ErrorInfo_00000001409BA920 tInfo = pObject->sub_00000001409AED00(pDesc, pExtra, pOptions);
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
    return ErrorInfo_00000001409BA920(0, 0, 0);
}
