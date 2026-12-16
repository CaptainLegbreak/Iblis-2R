// Destroys a range of 0x48-byte entries, each holding two allocator-owned buffers (a negative capacity marks a
// buffer that is not owned): the second buffer first, then the first.
class Allocator_14061D150
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Free(void* pBlock);        // 0x20
};
Allocator_14061D150* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the tree types it as a plain struct with a vtable pointer; a class with the Free slot gives the virtual call

struct Buffer_14061D150
{
    void* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    void Release()
    {
        if (nCapacity >= 0)
        {
            void* pBlock = pData;
            sub_0000000140BB4BD0()->Free(pBlock);
            pData = nullptr;
        }
    }
};

struct Entry_14061D150
{
    char unk0x00[0x10];
    Buffer_14061D150 tFirst;                // 0x10
    Buffer_14061D150 tSecond;               // 0x28
    char unk0x40[0x8];
};

// 0x000000014061D150
void sub_000000014061D150(Entry_14061D150* pFirst, Entry_14061D150* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->tSecond.Release();
        pFirst->tFirst.Release();
    }
}
