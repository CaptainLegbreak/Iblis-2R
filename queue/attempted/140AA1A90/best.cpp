// iblis: eh:sc
// Move-assigns a small-buffer callable: destroys the held callable, then takes the other's. A callable that fits the
// 0x28-byte inline storage (alignment 8 or less) is moved into it; a larger one is moved into fresh storage, or its heap
// block is simply taken over; a callable that reports no layout is taken over as it is.
struct Layout_140AA1A90
{
    unsigned long long nSize;               // 0x00
    unsigned long long nAlign;              // 0x08
    bool bValid;                            // 0x10
};

struct Callable_140AA1A90
{
    virtual void Destroy(int nFlags);
    virtual void Invoke();
    virtual Layout_140AA1A90 GetLayout() const;
    virtual void MoveTo(void* pWhere);
};

struct IAllocator_140AA1A90;
struct IAllocatorVtbl_140AA1A90
{
    void* pSlot0;
    void* (*pfnAllocate)(IAllocator_140AA1A90* pThis, unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_140AA1A90
{
    IAllocatorVtbl_140AA1A90* pVtbl;
};
IAllocator_140AA1A90* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs Only the allocate slot is used here.

struct Function_140AA1A90;
void sub_000000014005EF70(Function_140AA1A90* pFunction);   // 0x000000014005EF70
// iblis: differs The tagged word is this unit's callable holder.

struct Function_140AA1A90
{
    union
    {
        unsigned char bOnHeap : 1;
        unsigned long long nTagged;
        unsigned char aStorage[0x28];
    };

    __forceinline Callable_140AA1A90* Get()
    {
        if (bOnHeap)
            return (Callable_140AA1A90*)(nTagged & ~1ull);
        return (Callable_140AA1A90*)this;
    }

    __forceinline void Destroy()
    {
        if (Callable_140AA1A90* pCallable = Get())
        {
            pCallable->Destroy(0);
            sub_000000014005EF70(this);
        }
    }

    __forceinline void Release()
    {
        if (Callable_140AA1A90* pCallable = Get())
        {
            pCallable->Destroy(0);
            sub_000000014005EF70(this);
        }
    }

    void MoveFrom(Function_140AA1A90& tOther) noexcept;
    Function_140AA1A90& operator=(Function_140AA1A90&& tOther) noexcept;
};

__forceinline void Function_140AA1A90::MoveFrom(Function_140AA1A90& tOther) noexcept
{
    Callable_140AA1A90* pCallable = tOther.Get();
    if (!pCallable)
        return;
    Layout_140AA1A90 tLayout = pCallable->GetLayout();
    if (tLayout.bValid && !((tLayout.nSize > 0x28 || tLayout.nAlign > 8) && tOther.bOnHeap))
    {
        unsigned long long nSize = tLayout.nSize;
        void* pWhere;
        if (tLayout.nSize <= 0x28 && tLayout.nAlign <= 8)
            pWhere = this;
        else
        {
            IAllocator_140AA1A90* pAllocator = sub_0000000140B3AC60();
            pWhere = pAllocator->pVtbl->pfnAllocate(pAllocator, nSize, 16);
            if (pWhere != this)
                nTagged = (unsigned long long)pWhere | 1;
        }
        pCallable->MoveTo(pWhere);
        tOther.Release();
        return;
    }
    nTagged = (unsigned long long)tOther.Get() | 1;
    tOther.nTagged = 1;
    return;
}

// 0x0000000140AA1A90
Function_140AA1A90& Function_140AA1A90::operator=(Function_140AA1A90&& tOther) noexcept
{
    Destroy();
    MoveFrom(tOther);
    return *this;
}
