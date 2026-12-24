// Destroys a range of 0xD0-byte entries, each holding two allocator-owned buffers (a negative capacity marks a
// buffer that is not owned): the one at +0x58 first, then the one at +0x38, which is also cleared.
class Allocator_14088E030
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Free(void* pBlock);        // 0x20
};
Allocator_14088E030* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the tree types it as a plain struct with a vtable pointer; a class with the Free slot gives the virtual call

struct Buffer_14088E030
{
    void* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    void Destroy()
    {
        if (nCapacity >= 0)
        {
            void* pBlock = pData;
            sub_0000000140B3AC60()->Free(pBlock);
        }
    }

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

struct Entry_14088E030
{
    char unk0x00[0x38];
    Buffer_14088E030 tFirst;                // 0x38
    char unk0x50[0x58 - 0x50];
    Buffer_14088E030 tSecond;               // 0x58
    char unk0x70[0xD0 - 0x70];
};

// 0x000000014088E030
void sub_000000014088E030(Entry_14088E030* pFirst, Entry_14088E030* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->tSecond.Destroy();
        pFirst->tFirst.Release();
    }
}
