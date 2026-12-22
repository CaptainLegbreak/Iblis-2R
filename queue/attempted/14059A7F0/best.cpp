// Removes the element at an index by moving the last element into its place and dropping the last one.
extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct Resource_14090D6F0
{
    void Release();   // 0x000000014090D6F0
};

struct Block_14059A7F0
{
    long long a0;
    long long a8;

    Block_14059A7F0(const Block_14059A7F0& o) { memcpy(this, &o, sizeof(*this)); }
    Block_14059A7F0& operator=(const Block_14059A7F0& o) { memcpy(this, &o, sizeof(*this)); return *this; }
};

struct Entry_14059A7F0
{
    Block_14059A7F0 tBlock;                 // 0x00
    int n10;                                // 0x10
    bool b14;                               // 0x14
    bool b15;                               // 0x15
    Resource_14090D6F0* pResource;          // 0x18

    Entry_14059A7F0(Entry_14059A7F0&& t) : tBlock(t.tBlock)
    {
        b14 = t.b14;
        b15 = t.b15;
        n10 = t.n10;
        pResource = t.pResource;
        t.pResource = nullptr;
    }
    Entry_14059A7F0& operator=(Entry_14059A7F0&& t)
    {
        tBlock = t.tBlock;
        n10 = t.n10;
        b14 = t.b14;
        b15 = t.b15;
        Resource_14090D6F0* p = t.pResource;
        t.pResource = nullptr;
        if (pResource)
            pResource->Release();
        pResource = p;
        return *this;
    }
    ~Entry_14059A7F0()
    {
        if (pResource)
            pResource->Release();
    }
};

struct Owner_14059A7F0
{
    char pad00[0x38];
    Entry_14059A7F0* pBegin;                // 0x38
    Entry_14059A7F0* pEnd;                  // 0x40

    void RemoveAt(unsigned long long nIndex);
};

// 0x000000014059A7F0
void Owner_14059A7F0::RemoveAt(unsigned long long nIndex)
{
    Entry_14059A7F0 tLast(static_cast<Entry_14059A7F0&&>(pEnd[-1]));
    pBegin[nIndex] = static_cast<Entry_14059A7F0&&>(tLast);
    pEnd[-1].~Entry_14059A7F0();
    --pEnd;
}
