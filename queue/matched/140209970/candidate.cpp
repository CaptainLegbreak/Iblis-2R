// Destroys a range of 0x30-byte entries, each holding two allocator-owned buffers (a negative capacity marks a
// buffer that is not owned): the second buffer first, then the first.
class Allocator_140209970
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Free(void* pBlock);        // 0x20
};
Allocator_140209970* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the tree types it as a plain struct with a vtable pointer; a class with the Free slot gives the virtual call

struct Buffer_140209970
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
            pData = nullptr;
        }
    }
};

struct Entry_140209970
{
    Buffer_140209970 tFirst;                // 0x00
    Buffer_140209970 tSecond;               // 0x18
};

// 0x0000000140209970
void sub_0000000140209970(Entry_140209970* pFirst, Entry_140209970* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->tSecond.Release();
        pFirst->tFirst.Release();
    }
}
