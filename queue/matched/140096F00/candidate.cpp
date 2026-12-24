struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60

struct String_140096F00
{
    void* data;
    __int64 size;
    __int64 capacity;
    char storage[16];

    ~String_140096F00()
    {
        if (capacity >= 0)
        {
            void* ptr = data;
            sub_0000000140B3AC60()->Free(ptr);
        }
    }
};

struct Entry_140096F00
{
    String_140096F00 first, second, third;
    __int64 extra;
};

// 0x0000000140096F00
void sub_140096F00_DestroyRange(Entry_140096F00* first, Entry_140096F00* last)
{
    for (; first != last; ++first)
        first->~Entry_140096F00();
}
