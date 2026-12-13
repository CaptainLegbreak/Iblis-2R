// Deleter: destroys the object (clearing its first field and emptying its three lists, last first) and returns it to the pool allocator.

struct PoolAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Pools
{
    char pad000[0x1A8];
    PoolAllocator tAllocator;      // +0x1A8
};

Pools* sub_00000001407C14D0();   // 0x00000001407C14D0

struct Link
{
    Link* pNext;
    Link* pPrev;
};

void sub_00000001407C1BD0(Link* pHead);   // 0x00000001407C1BD0

struct List_1407C1C10
{
    Link tHead;

    ~List_1407C1C10()
    {
        sub_00000001407C1BD0(&tHead);
    }
};

struct Object_1407C1C10
{
    void* pOwner;                           // 0x00
    char aUnk08[0x18 - 0x08];
    List_1407C1C10 aLists[3];               // 0x18

    ~Object_1407C1C10()
    {
        pOwner = nullptr;
    }
};

struct Deleter_1407C1C10
{
    void operator()(Object_1407C1C10* pObject) const;
};

// 0x00000001407C1C10
void Deleter_1407C1C10::operator()(Object_1407C1C10* pObject) const
{
    if (pObject)
    {
        pObject->~Object_1407C1C10();
        sub_00000001407C14D0()->tAllocator.Free(pObject);
    }
}
