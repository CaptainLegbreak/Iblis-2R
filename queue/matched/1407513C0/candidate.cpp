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

Pools* sub_0000000140750C80();   // 0x0000000140750C80

struct Link
{
    Link* pNext;
    Link* pPrev;
};

void sub_0000000140751380(Link* pHead);   // 0x0000000140751380

struct List_1407513C0
{
    Link tHead;

    ~List_1407513C0()
    {
        sub_0000000140751380(&tHead);
    }
};

struct Object_1407513C0
{
    void* pOwner;                           // 0x00
    char aUnk08[0x18 - 0x08];
    List_1407513C0 aLists[3];               // 0x18

    ~Object_1407513C0()
    {
        pOwner = nullptr;
    }
};

struct Deleter_1407513C0
{
    void operator()(Object_1407513C0* pObject) const;
};

// 0x00000001407513C0
void Deleter_1407513C0::operator()(Object_1407513C0* pObject) const
{
    if (pObject)
    {
        pObject->~Object_1407513C0();
        sub_0000000140750C80()->tAllocator.Free(pObject);
    }
}
