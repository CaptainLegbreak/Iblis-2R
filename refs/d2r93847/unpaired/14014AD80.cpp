// 0x000000014014AD80  Source/D2Client/Game/ControllerManager.cpp
// D2R-only (controller): registers a callback: moves the given bc::function into a new entry with the next id
// (+0x18, then counted up), moves the entry onto the callback vector (a bc vector push_back: the entry may live in
// the vector itself; 0x14014D0A0 grows it) and returns the id. The emptied temporary's function is destroyed (its
// implementation, inline or on the heap, destroys itself; heap storage goes back to the allocator).

typedef unsigned long long size_t;

inline void* operator new(size_t nSize, void* pWhere) noexcept
{
    return pWhere;
}

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(DamageAllocator* pAllocator, void* pBlock);   // +0x20
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

struct FunctionImpl
{
    virtual void Destroy(int bFree);
};

struct Function
{
    size_t nTaggedPointer;                           // +0x00
    int aStorage[8];                  // +0x08

    Function() : nTaggedPointer(1)
    {
        for (int i = 0; i < 8; ++i)
        {
            aStorage[i] = 0;
        }
    }

    Function(Function&& tOther) : nTaggedPointer(1)
    {
        MoveFrom(tOther);
    }

    Function& operator=(Function&& tOther)
    {
        if (&tOther != this)
        {
            MoveFrom(tOther);
        }

        return *this;
    }

    ~Function()
    {
        if (FunctionImpl* pImpl = Impl())
        {
            pImpl->Destroy(0);
            if (nTaggedPointer & 1)
            {
                DamageAllocator* pAllocator = FOG_GetAllocator();
                void (*pfFree)(DamageAllocator*, void*) = pAllocator->pVTable->pfFree;
                pfFree(pAllocator, Impl());
            }
        }
    }

    FunctionImpl* Impl()
    {
        return (nTaggedPointer & 1) ? reinterpret_cast<FunctionImpl*>(nTaggedPointer & ~1ull) : reinterpret_cast<FunctionImpl*>(this);
    }

    Function* MoveFrom(Function& tOther);   // 0x000000014013FBB0
};

struct ControllerCallback
{
    Function tFunction;                              // +0x00
    size_t nId;                                      // +0x28
};

struct ControllerCallbackVector
{
    ControllerCallback* pData;                       // +0x00
    size_t nSize;                                    // +0x08
    size_t nCapacity : 63;                           // +0x10
    size_t bInline : 1;

    void Reserve(size_t nCapacity);   // 0x000000014014D0A0

    void PushBack(ControllerCallback&& tValue)
    {
        const size_t nIndex = &tValue - pData;
        if (nSize == nCapacity)
        {
            Reserve(nCapacity + 1);
        }

        ControllerCallback* pSlot = pData + nSize;
        if (nIndex < nSize)
        {
            new (pSlot) ControllerCallback(static_cast<ControllerCallback&&>(pData[nIndex]));
        }
        else
        {
            new (pSlot) ControllerCallback(static_cast<ControllerCallback&&>(tValue));
        }

        ++nSize;
    }
};

struct ControllerCallbacks
{
    ControllerCallbackVector tCallbacks;             // +0x00
    size_t nNextId;                                  // +0x18
};

// 0x000000014014AD80
size_t sub_000000014014AD80(ControllerCallbacks* pCallbacks, Function& tFunction)
{
    ControllerCallback tCallback;
    tCallback.tFunction = static_cast<Function&&>(tFunction);
    tCallback.nId = pCallbacks->nNextId++;
    pCallbacks->tCallbacks.PushBack(static_cast<ControllerCallback&&>(tCallback));
    return tCallback.nId;
}
