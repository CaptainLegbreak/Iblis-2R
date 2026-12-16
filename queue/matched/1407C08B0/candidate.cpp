// Destroys a range of 0x158-byte entries, each holding two allocator-owned buffers (a negative capacity marks a
// buffer that is not owned): the second buffer first, then the first.
class Allocator_1407C08B0
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Free(void* pBlock);        // 0x20
};
Allocator_1407C08B0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the tree types it as a plain struct with a vtable pointer; a class with the Free slot gives the virtual call

struct Buffer_1407C08B0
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
        }
    }
};

struct Entry_1407C08B0
{
    Buffer_1407C08B0 tFirst;                // 0x00
    char unk0x18[0x120 - 0x18];
    Buffer_1407C08B0 tSecond;               // 0x120
    char unk0x138[0x158 - 0x138];
};

// 0x00000001407C08B0
void sub_00000001407C08B0(Entry_1407C08B0* pFirst, Entry_1407C08B0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->tSecond.Release();
        pFirst->tFirst.Release();
    }
}
