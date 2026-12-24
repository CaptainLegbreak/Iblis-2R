// Destroys a range of 0x48-byte entries, each holding two allocator-owned buffers (a negative capacity marks a
// buffer that is not owned): the second buffer first, then the first.
class Allocator_1405AD7F0
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Free(void* pBlock);        // 0x20
};
Allocator_1405AD7F0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the tree types it as a plain struct with a vtable pointer; a class with the Free slot gives the virtual call

struct Buffer_1405AD7F0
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

struct Entry_1405AD7F0
{
    char unk0x00[0x10];
    Buffer_1405AD7F0 tFirst;                // 0x10
    Buffer_1405AD7F0 tSecond;               // 0x28
    char unk0x40[0x8];
};

// 0x00000001405AD7F0
void sub_00000001405AD7F0(Entry_1405AD7F0* pFirst, Entry_1405AD7F0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->tSecond.Release();
        pFirst->tFirst.Release();
    }
}
