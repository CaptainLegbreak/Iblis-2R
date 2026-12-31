#include <atomic>
void sub_0000000140776D20(void* dest, const void* source, long long length); // 0x0000000140776D20

// An object with a count of its references.
struct Object_1407896E0
{
    virtual void Slot0();
    virtual void Destroy();                 // 0x08
    std::atomic<int> nRefs;                 // 0x08
};
struct Entry_1407896E0
{
    Object_1407896E0* pObject;              // 0x00
    void* p0008;                            // 0x08

    ~Entry_1407896E0()
    {
        Object_1407896E0* const p = pObject;
        if (p && p->nRefs-- == 1)
            p->Destroy();
    }
};

// A small array: the top bit of the size says that the entries are on the heap, otherwise they follow the size.
struct SmallArray_1407896E0
{
    unsigned int nSizeAndHeap;              // 0x00
    unsigned int n0004;
    Entry_1407896E0* pHeap;                 // 0x08

    Entry_1407896E0* Inline() { return (Entry_1407896E0*)(((unsigned long long)this + 0xF) & ~7ull); }
    Entry_1407896E0* Data() { return (int)nSizeAndHeap < 0 ? pHeap : Inline(); }
    unsigned int Size() const { return nSizeAndHeap & 0x7FFFFFFF; }
    void SetSize(unsigned int n) { nSizeAndHeap = n | (nSizeAndHeap & 0x80000000); }

    void Erase(unsigned int nFirst, unsigned int nLast);
};

// Takes the entries [nFirst, nLast) out, dropping their references, and moves the later ones down.
// 0x00000001407896E0
void SmallArray_1407896E0::Erase(unsigned int nFirst, unsigned int nLast)
{
    Entry_1407896E0* pEnd = Data() + nLast;
    for (long long i = (int)(nFirst - nLast); i < 0; ++i)
        pEnd[i].~Entry_1407896E0();
    const unsigned int nTail = Size() - nLast;
    if (nTail)
    {
        Entry_1407896E0* const pTo = Data() + nFirst;
        Entry_1407896E0* const pFrom = Data() + nLast;
        sub_0000000140776D20(pTo, pFrom, nTail * sizeof(Entry_1407896E0));
    }
    SetSize(nTail + nFirst);
}
