// 0x0000000140A1F2A0  owner of a bc vector of unique pointers (D2R-only, file not identified)
// D2R-only: when the owner is enabled (+0x29), runs the object's second virtual function (blz's unique_ptr
// operator->, mem_unique_ptr.h line 226, asserts it is set) and moves the pointer onto the owner's vector (a bc
// vector<unique_ptr> push_back: the pointer may live in the vector itself; growth by half again of the capacity, the
// elements moved by 0x140A1F800).
#include "D2Assert.h"

typedef unsigned long long size_t;

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pReserved0)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, size_t nSize, size_t nAlign);   // +0x08
    void (*pReserved10[2])();
    void (*pfFree)(DamageAllocator* pAllocator, void* pBlock);                    // +0x20
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0
bool D2_ReportSizeComparison(D2DetailedAssertSite* pSite, const size_t* pValue, const size_t* pMax);   // 0x0000000140075BF0

template <typename T>
inline const T& BlzMax(const T& a, const T& b)
{
    return b >= a ? b : a;
}

struct OwnedObject
{
    virtual void Destroy(int bFree);
    virtual void Activate();
};

struct OwnedObjectPtr
{
    OwnedObject* pObject;

    OwnedObject* operator->() const
    {
#line 226 "package_cache\\blz\\3.11.4\\include\\blz\\mem_unique_ptr.h"
        D2_ASSERT(pObject != nullptr);
        return pObject;
    }
};

struct OwnedObjectVector
{
    OwnedObjectPtr* pData;                           // +0x00
    size_t nSize;                                    // +0x08
    size_t nCapacity : 63;                           // +0x10
    size_t bInline : 1;

    size_t MaxSize()
    {
        return 0x0FFFFFFFFFFFFFFF;
    }

    void MoveTo(OwnedObjectPtr* pNewData);   // 0x0000000140A1F800

    void Reserve(size_t n)
    {
        if (n > MaxSize())
        {
            if ([&n, this](...) -> bool
                {
#line 421 "package_cache\\blz\\3.11.4\\include\\blz\\vector.h"
                    static D2DetailedAssertSite site = { __FILE__, __LINE__, "n", "Assertion Failed", "BC_ASSERT: n <= max_size()" };
                    const size_t nMax = MaxSize();
                    return D2_ReportSizeComparison(&site, &n, &nMax);
                }())
                __debugbreak();
        }

        size_t nNewCapacity = n;
        if (nNewCapacity <= this->nCapacity)
        {
            return;
        }

        {
            const size_t nGrown = this->nCapacity + this->nCapacity / 2;
            nNewCapacity = BlzMax(nNewCapacity, nGrown);
    
            this->nCapacity = nNewCapacity;
            DamageAllocator* pAllocator = FOG_GetAllocator();
            void* (*pfAlloc)(DamageAllocator*, size_t, size_t) = pAllocator->pVTable->pfAlloc;
            OwnedObjectPtr* pNewData = static_cast<OwnedObjectPtr*>(pfAlloc(pAllocator, nNewCapacity * sizeof(OwnedObjectPtr), 0x10));
            MoveTo(pNewData);
            this->bInline = 0;
            this->pData = pNewData;
        }
    }

    void PushBack(OwnedObjectPtr&& tValue)
    {
        const size_t nIndex = &tValue - pData;
        if (nSize == nCapacity)
        {
            Reserve(nCapacity + 1);
        }

        OwnedObjectPtr* pSlot = pData + nSize;
        OwnedObject* pObject;
        if (nIndex < nSize)
        {
            pObject = pData[nIndex].pObject;
            pData[nIndex].pObject = nullptr;
            pSlot->pObject = pObject;
        }
        else
        {
            pObject = tValue.pObject;
            tValue.pObject = nullptr;
            pSlot->pObject = pObject;
        }

        ++nSize;
    }
};

struct ObjectOwner
{
    OwnedObjectVector tObjects;                      // +0x00
    char _unk0x18[0x11];
    bool bEnabled;                                   // +0x29
};

// 0x0000000140A1F2A0
void sub_0000000140A1F2A0(ObjectOwner* pOwner, OwnedObjectPtr& tObject)
{
    if (pOwner->bEnabled)
    {
        tObject->Activate();
        pOwner->tObjects.PushBack(static_cast<OwnedObjectPtr&&>(tObject));
    }
}
