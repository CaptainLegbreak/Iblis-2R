// 0x000000014107E1C0  destroys an object made by its allocator: runs its virtual destructor, then gives the
// memory back to the allocator it keeps at +0x10 (virtual slot 4).
// D2R-only (allocator-owned objects).

struct sub_000000014107E1C0_Allocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);                  // slot 4
};

struct sub_000000014107E1C0_Object
{
    virtual ~sub_000000014107E1C0_Object();

    void* p08;                                         // +0x08
    sub_000000014107E1C0_Allocator* pAllocator;        // +0x10
};

// 0x000000014107E1C0
void sub_000000014107E1C0(sub_000000014107E1C0_Object* pObject)
{
    if (pObject)
    {
        sub_000000014107E1C0_Allocator* pAllocator = pObject->pAllocator;
        pObject->~sub_000000014107E1C0_Object();
        pAllocator->Free(pObject);
    }
}
