// Destroys a range of 0x30-byte entries, each holding two allocator-owned buffers (a negative capacity marks a
// buffer that is not owned): the second buffer first, then the first.
class Allocator_14024ECE0
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Free(void* pBlock);        // 0x20
};
Allocator_14024ECE0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the tree types it as a plain struct with a vtable pointer; a class with the Free slot gives the virtual call

struct Buffer_14024ECE0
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

struct Entry_14024ECE0
{
    Buffer_14024ECE0 tFirst;                // 0x00
    Buffer_14024ECE0 tSecond;               // 0x18
};

// 0x000000014024ECE0
void sub_000000014024ECE0(Entry_14024ECE0* pFirst, Entry_14024ECE0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->tSecond.Release();
        pFirst->tFirst.Release();
    }
}
