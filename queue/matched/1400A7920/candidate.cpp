struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0

struct String_1400A7920
{
    void* data;
    __int64 size;
    __int64 capacity;
    char storage[16];

    ~String_1400A7920()
    {
        if (capacity >= 0)
        {
            void* ptr = data;
            sub_0000000140BB4BD0()->Free(ptr);
        }
    }
};

struct Entry_1400A7920
{
    String_1400A7920 first, second, third;
    __int64 extra;
};

// 0x00000001400A7920
void sub_1400A7920_DestroyRange(Entry_1400A7920* first, Entry_1400A7920* last)
{
    for (; first != last; ++first)
        first->~Entry_1400A7920();
}
