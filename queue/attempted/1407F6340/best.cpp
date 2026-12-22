extern int g_0000000141D38140;   // 0x0000000141D38140

struct Entry_1407F6340
{
    void* pObject;          // 0x00
    unsigned int nCount;    // 0x08
};

// Small vector of 16-byte entries: the top bit of the first word says the entries live on the heap (pointer at +8),
// otherwise they are stored inline right after the header.
struct SmallArray_1407FA800
{
    unsigned int bits;          // 0x00: size, bit 31 = heap
    unsigned int pad;
    Entry_1407F6340* heap;      // 0x08

    __forceinline Entry_1407F6340* Data() { return (int)bits < 0 ? heap : (Entry_1407F6340*)((unsigned long long)((char*)this + 0xF) & ~7ull); }
    unsigned int Size() const { return bits & 0x7FFFFFFF; }
    void Erase(unsigned first, unsigned last);   // 0x00000001407FA800

    __forceinline unsigned int Find(void* pObject)
    {
        unsigned int nFound = 0xFFFFFFFF;
        unsigned int i = 0;
        unsigned int nSize = Size();
        if (nSize)
        {
            Entry_1407F6340* pData = Data();
            for (; i < nSize; ++i)
            {
                if (pData[i].pObject == pObject)
                {
                    nFound = i;
                    break;
                }
            }
        }
        return nFound;
    }
};

struct Registry_1407F6340
{
    char pad00[0x18];
    SmallArray_1407FA800 tEntries;  // 0x18
};

// Drops one use of the object in the registry; the last use takes its entry out.
// 0x00000001407F6340
void sub_00000001407F6340(void* pObject, Registry_1407F6340** ppRegistry)
{
    Registry_1407F6340* pRegistry = *ppRegistry;
    if (pRegistry)
    {
        unsigned int nIndex = pRegistry->tEntries.Find(pObject);
        if (nIndex != (unsigned int)g_0000000141D38140 && pRegistry->tEntries.Data()[nIndex].nCount > 0
            && --pRegistry->tEntries.Data()[nIndex].nCount == 0)
            pRegistry->tEntries.Erase(nIndex, nIndex + 1);
    }
}
