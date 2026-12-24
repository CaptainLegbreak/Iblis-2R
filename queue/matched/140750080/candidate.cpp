// Destroys a range of 0x158-byte entries, each holding two allocator-owned buffers (a negative capacity marks a
// buffer that is not owned): the second buffer first, then the first.
class Allocator_140750080
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Free(void* pBlock);        // 0x20
};
Allocator_140750080* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the tree types it as a plain struct with a vtable pointer; a class with the Free slot gives the virtual call

struct Buffer_140750080
{
    void* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    void Release()
    {
        if (nCapacity >= 0)
        {
            void* pBlock = pData;
            sub_0000000140B3AC60()->Free(pBlock);
        }
    }
};

struct Entry_140750080
{
    Buffer_140750080 tFirst;                // 0x00
    char unk0x18[0x120 - 0x18];
    Buffer_140750080 tSecond;               // 0x120
    char unk0x138[0x158 - 0x138];
};

// 0x0000000140750080
void sub_0000000140750080(Entry_140750080* pFirst, Entry_140750080* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->tSecond.Release();
        pFirst->tFirst.Release();
    }
}
