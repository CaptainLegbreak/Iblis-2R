// An index into an array; a function that finds nothing returns the shared invalid index.
struct Index_140782400
{
    int nValue;

    bool operator==(const Index_140782400& t) const { return nValue == t.nValue; }
    bool operator!=(const Index_140782400& t) const { return nValue != t.nValue; }
};
extern Index_140782400 g_0000000141C48F60;   // 0x0000000141C48F60
// iblis: differs the invalid index is an index object, not a plain int: read as one, the compiler keeps it in eax as the original does

struct SmallArray_000000014077F7A0;
void sub_000000014077F7A0(SmallArray_000000014077F7A0* pArray);   // 0x000000014077F7A0
struct SmallArray_140782170
{
    bool sub_0000000140782170(unsigned int nNew);   // 0x0000000140782170
};
struct Place_140781750 {};
__forceinline void* operator new(unsigned long long, void* pMemory, Place_140781750) noexcept { return pMemory; }
__forceinline void operator delete(void*, void*, Place_140781750) noexcept {}

// A growable array that keeps its first elements inside itself.
template <class T, unsigned int nInline> struct SmallArray
{
    unsigned int nCountAndFlag;             // 0x00: the top bit is set while the elements are on the heap
    union
    {
        struct
        {
            T* pElements;                   // 0x08
            unsigned int nCapacity;         // 0x10
        } tHeap;
        unsigned char aInline[nInline * sizeof(T) + 3];
    };

    __forceinline bool IsHeap() const { return (unsigned char)(nCountAndFlag >> 31) != 0; }
    __forceinline unsigned int Count() const { return nCountAndFlag & 0x7FFFFFFF; }
    __forceinline void SetCount(unsigned int nNew) { nCountAndFlag = (nCountAndFlag & 0x80000000) | nNew; }
    __forceinline T* Elements() { return (nCountAndFlag & 0x80000000) ? tHeap.pElements : (T*)(((unsigned long long)aInline + 3) & ~3ull); }
    __forceinline T& operator[](unsigned int i) { return Elements()[i]; }
    template <class K> __forceinline Index_140782400 Find(const K& tWanted)
    {
        for (unsigned int i = 0; i < Count(); ++i)
        {
            if (Elements()[i] == tWanted)
                return Index_140782400{(int)i};
        }
        return g_0000000141C48F60;
    }
};
struct Spaces_140781750 : SmallArray<unsigned int, 128>
{
    __forceinline Spaces_140781750() { nCountAndFlag = 0; }
    __forceinline ~Spaces_140781750() { sub_000000014077F7A0((SmallArray_000000014077F7A0*)this); }
    __forceinline unsigned int Capacity() const
    {
        unsigned int nCapacity = tHeap.nCapacity;
        if (!IsHeap())
            nCapacity = 128;
        return nCapacity;
    } 
    __forceinline bool Reserve(unsigned int nNew)
    {
        if (nNew > 128 || IsHeap())
        {
            const unsigned int nGrown = nNew + (nNew >> 1) + 8;
            if (nGrown < nNew)
                return false;
            return ((SmallArray_140782170*)this)->sub_0000000140782170(nGrown);
        }
        return true;
    }
    __forceinline Index_140782400 Add(const unsigned int& nNew)
    {
        const unsigned int nIndex = Count();
        if (nIndex >= Capacity())
        {
            const unsigned int nNeed = nIndex + 1;
            if (nNeed > 128 || IsHeap())
            {
                const unsigned int nGrown = nNeed + (nNeed >> 1) + 8;
                if (nGrown < nNeed || !((SmallArray_140782170*)this)->sub_0000000140782170(nGrown))
                    return g_0000000141C48F60;
            }
        } 
        SetCount(nIndex + 1);
        new (&Elements()[nIndex], Place_140781750()) unsigned int(nNew);
        return Index_140782400{(int)nIndex};
    }
};

// What a resource is bound to.
struct Resource_140781750
{
    int nId;                                // 0x00
    char a04[0x54];

    bool operator==(const int& n) const { return nId == n; }
};
struct Binding_140781750
{
    int n00;                                // 0x00
    int nResource;                          // 0x04
    unsigned int nSpace;                    // 0x08
    int n0C;                                // 0x0C
};
struct Layout_140781750
{
    char a00[0x1C];
    unsigned int nSpaces;                   // 0x1C
    char a20[0x20];
    SmallArray<Resource_140781750, 1> tResources;   // 0x40 (its inside ends at 0xA8)
    SmallArray<Binding_140781750, 1> tBindings;     // 0xA8

    bool CountSpaces();
};

// Counts the different spaces that the bindings of known resources use.
// 0x0000000140781750
bool Layout_140781750::CountSpaces()
{
    Spaces_140781750 tSpaces;
    for (unsigned int i = 0; i < tBindings.Count(); ++i)
    {
        const Binding_140781750& t = tBindings[i];
        const int nResource = t.nResource;
        if (tResources.Find(nResource) == g_0000000141C48F60)
            continue;
        if (tSpaces.Find(t.nSpace) != g_0000000141C48F60)
            continue;
        if (tSpaces.Add(t.nSpace) == g_0000000141C48F60)
            return false;
    }
    nSpaces = tSpaces.Count();
    return true;
}
