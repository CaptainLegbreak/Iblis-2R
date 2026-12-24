// iblis: std:c++17

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
template<class T> struct ArgClass_E { T n; __forceinline ArgClass_E(const ArgClass_E& o) : n(o.n) {} };
template<class T> __forceinline T ArgCopy_E(const T& r) { return ArgClass_E<T>((const ArgClass_E<T>&)r).n; }
template<class T> __forceinline T ArgValue_E(T v) { return v; }
template<class T> struct Par_E { T n; __forceinline Par_E(T x) : n(x) {} };
template<class T> __forceinline T SampleA_E(const T& r) { const T n = r; _ReadWriteBarrier(); return n; }
template<class T> __forceinline T SampleB_E(const T& r) { _ReadWriteBarrier(); return r; }
extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Entry_140785220
{
    void* pObject;          // 0x00
    unsigned int nCount;    // 0x08
};

// Small vector of 16-byte entries: the top bit of the first word says the entries live on the heap (pointer at +8),
// otherwise they are stored inline right after the header.
struct SmallArray_1407896E0
{
    unsigned int bits;          // 0x00: size, bit 31 = heap
    unsigned int pad;
    Entry_140785220* heap;      // 0x08

    __forceinline Entry_140785220* Data() { if (bits >> 31) return heap; return (Entry_140785220*)(((unsigned long long)&heap + 7) & ~7ull); }
    unsigned int Size() const { return bits & 0x7FFFFFFF; }
    void Erase(unsigned first, unsigned last);   // 0x00000001407896E0

    __forceinline unsigned int Find(void* pObject)
    {

        struct W_nFound_0 { unsigned int v; }; W_nFound_0 w_nFound; w_nFound.v = 0xFFFFFFFF; unsigned int& nFound = w_nFound.v;
        { unsigned int i = 0; if ( i < (Size())) do
        {
            if (Data()[i].pObject == pObject)
            {
                nFound = i;
                break;
            }
             ++i;
        } while ( i < (Size())); }
        return nFound;
    }
};

struct Registry_140785220
{
    char pad00[0x18];
    SmallArray_1407896E0 tEntries;  // 0x18
};

// Drops one use of the object in the registry; the last use takes its entry out.
// 0x0000000140785220
void sub_0000000140785220(void* pObject, Registry_140785220** ppRegistry)
{
    Registry_140785220* o_pRegistry = *ppRegistry;
    Registry_140785220*& pRegistry = o_pRegistry;
    if (pRegistry)
    {
        unsigned int nIndex = pRegistry->tEntries.Find(ArgCopy_E(pObject));
        if (nIndex != (unsigned int)g_0000000141C48F60 && pRegistry->tEntries.Data()[nIndex].nCount > 0
            && --pRegistry->tEntries.Data()[nIndex].nCount == 0)
            { auto t_2472 = nIndex + 1; pRegistry->tEntries.Erase(nIndex, t_2472); }
    }
}
