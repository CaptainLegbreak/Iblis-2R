// iblis: std:c++17
// Creates an object from a description (when its first value is positive) and, if the owner accepts objects
// (+0x29), initialises it and appends it to the owner's blz::vector of owning pointers; otherwise it is destroyed.
// The class's operator new (through the lazily installed default allocator, as 0x14005D740 has it), its
// constructor and the vector's push_back/reserve are inlined. 24 open functions call this one.

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator_1400D7D30()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct PolymorphicObject
{
    virtual ~PolymorphicObject();
    virtual void Slot1();
};

struct OwnedObjectPtr
{
    PolymorphicObject* pObject;

    OwnedObjectPtr(PolymorphicObject* p) : pObject(p) {}
    PolymorphicObject* Release()
    {
        PolymorphicObject* pResult = pObject;
        pObject = nullptr;
        return pResult;
    }
    ~OwnedObjectPtr()
    {
        if (pObject)
        {
            delete pObject;
        }
    }
};

struct OwnedObjectVector
{
    OwnedObjectPtr* pData;                           // +0x00
    unsigned long long nSize;                        // +0x08
    unsigned long long nCapacity : 63;               // +0x10
    unsigned long long bInline : 1;

    void MoveTo(OwnedObjectPtr* pDest);   // 0x00000001407CFF30

    void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNewCapacity = (nCapacity >> 1) + nCapacity;
            if (nNewCapacity < nRequired)
                nNewCapacity = nRequired;
            nCapacity = nNewCapacity;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            OwnedObjectPtr* pNew = (OwnedObjectPtr*)pAllocator->Allocate(nNewCapacity * sizeof(OwnedObjectPtr), 16);
            MoveTo(pNew);
            bInline = 0;
            pData = pNew;
        }
    }

    void PushBack(OwnedObjectPtr&& tValue)
    {
        unsigned long long nIndex = &tValue - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        // new (&pData[nSize]) OwnedObjectPtr(std::move(...)): the slot's address is taken before the move
        OwnedObjectPtr* pSlot = &pData[nSize];
        if (nIndex < nSize)
            pSlot->pObject = pData[nIndex].Release();
        else
            pSlot->pObject = tValue.Release();
        ++nSize;
    }
};

struct ObjectDesc_1400D7D30
{
    float fValue0;          // 0x00
    float fValue4;          // 0x04
    bool bFlag8;            // 0x08
    float fValueC;          // 0x0C
    bool bFlag10;           // 0x10
    float fValue14;         // 0x14
};

extern const char g_000000014171B3D8[];   // 0x000000014171B3D8

struct Object_1400D7D30
{
    const void* pVtbl;      // 0x00
    bool bFlag8;            // 0x08
    bool bFlag9;            // 0x09
    bool bFlagA;            // 0x0A
    int nC;                 // 0x0C
    int n10;                // 0x10
    bool b14;               // 0x14
    float f18;              // 0x18
    float f1C;              // 0x1C
    float f20;              // 0x20
    int n24;                // 0x24
    float f28;              // 0x28

    Object_1400D7D30(bool bA, bool bB, float fC, float f14, float f0, float f4)
    {
        bFlag8 = bA;
        bFlag9 = bB;
        bFlagA = false;
        nC = 0;
        n10 = 0;
        b14 = false;
        pVtbl = g_000000014171B3D8;
        f18 = fC;
        f1C = f14;
        f20 = f0;
        n24 = 0;
        f28 = f4;
    }

    static void* operator new(unsigned long long nSize) noexcept { return GetAllocator_1400D7D30()->Allocate(nSize, 16); }
};

struct ObjectOwner_1400D7D30
{
    OwnedObjectVector tObjects;     // 0x00
    char pad18[0x11];
    bool bAcceptObjects;            // 0x29
};

// 0x00000001400D7D30
bool sub_00000001400D7D30(const ObjectDesc_1400D7D30* pDesc, void* pUnused, ObjectOwner_1400D7D30* pOwner)
{
    float fValue0 = pDesc->fValue0;
    if (fValue0 > 0.0f)
    {
        bool bFlag8 = pDesc->bFlag8;
        bool bFlag10 = pDesc->bFlag10;
        float fValueC = pDesc->fValueC;
        float fValue14 = pDesc->fValue14;
        float fValue4 = pDesc->fValue4;

        OwnedObjectPtr tObject(reinterpret_cast<PolymorphicObject*>(new Object_1400D7D30(bFlag8, bFlag10, fValueC, fValue14, fValue0, fValue4)));
        if (pOwner->bAcceptObjects)
        {
            tObject.pObject->Slot1();
            pOwner->tObjects.PushBack(static_cast<OwnedObjectPtr&&>(tObject));
        }
        return true;
    }
    return false;
}
