// A handle: the slot's index, its generation and the world's number.
struct Id_1406FCF10
{
    int nIndex;                             // 0x00
    unsigned short nGeneration;             // 0x04
    unsigned short nWorld;                  // 0x06
};
struct Def_1406FCF10
{
    char cType;                             // 0x00
    char pad01[0x03];
    Id_1406FCF10 tFirst;                    // 0x04
    Id_1406FCF10 tSecond;                   // 0x0C
};
struct Body_1406FCF10
{
    int nIndex;                             // 0x000
    char pad004[0x194];
    unsigned short nGeneration;             // 0x198
    char pad19A[0x26];
};
struct Element_1406FDCD0
{
    char unk0x00[0xAC];
    int nNext;                              // 0xAC
    char unk0xB0[0x20];
    unsigned short nGeneration;             // 0xD0
    char unk0xD2[0x0E];
};
// An array whose free elements are linked by index; it grows by half.
struct IdPool_1406FDCD0
{
    Element_1406FDCD0* pElements;           // 0x00
    int nCount;                             // 0x08
    int nCapacity;                          // 0x0C
    int nEnd;                               // 0x10
    int nFree;                              // 0x14

    __forceinline void Free(int nIndex)
    {
        pElements[nIndex].nNext = nFree;
        --nCount;
        nFree = nIndex;
    }
};
int sub_00000001406FDCD0(IdPool_1406FDCD0* pPool);   // 0x00000001406FDCD0
template <class T> struct ArrayView { T* pData; __forceinline T& operator[](unsigned long long nIndex) const { return pData[nIndex]; } };
template <class T, class I> __forceinline T& At(T* pData, I nIndex) { ArrayView<T> tView; tView.pData = pData; const ArrayView<T>& rView = tView; return rView[(long long)nIndex]; }
template <class T, class I> __forceinline T& At2(T* pData, I nIndex) { return pData[nIndex]; }
struct Index { int n; };
struct WideIndex { long long n; };
struct World_1406FCF10
{
    char pad000[0x4CC];
    volatile int nLocked;                   // 0x4CC (every function of this library that reads it loads and then tests it)
    char pad4D0[0x34];
    unsigned short nWorld;                  // 0x504
    char pad506[0xF2];
    Body_1406FCF10* pBodies;                // 0x5F8
    char pad600[0x04];
    int nBodies;                            // 0x604
    char pad608[0xF8];
    IdPool_1406FDCD0 tJoints;               // 0x700

    __forceinline bool IsBody(int nIndex) const { return nIndex >= 0 && nIndex < (int)nBodies && pBodies[nIndex].nIndex == nIndex; }
    __forceinline const Body_1406FCF10* Find(int nIndex) const { return nIndex >= 0 && nIndex < nBodies && pBodies[nIndex].nIndex == nIndex ? &pBodies[nIndex] : nullptr; }
    __forceinline bool Same(int nIndex, unsigned short nGeneration) const { return pBodies[nIndex].nGeneration == nGeneration; }
    __forceinline bool SameV(int nIndex, unsigned short nGeneration) const { return At(pBodies, nIndex).nGeneration == nGeneration; }
    __forceinline bool SameR(const int& nIndex, const unsigned short& nGeneration) const { return pBodies[nIndex].nGeneration == nGeneration; }
    __forceinline unsigned short Generation(int nIndex) const { return pBodies[nIndex].nGeneration; }
    template <class I> __forceinline bool IsBodyT(I nIndex) const { return (int)nIndex >= 0 && (int)nIndex < nBodies && pBodies[nIndex].nIndex == (int)nIndex; }
    template <class I> __forceinline bool SameT(I nIndex, unsigned short nGeneration) const { return pBodies[nIndex].nGeneration == nGeneration; }
    __forceinline bool IsBodyR(const int& nIndex) const { return nIndex >= 0 && nIndex < nBodies && pBodies[nIndex].nIndex == nIndex; }
    __forceinline bool IsLive(const Id_1406FCF10& tId) const { return pBodies[tId.nIndex].nGeneration == tId.nGeneration; }
};
struct Item;
extern Item** g_00000001418A7498;   // 0x00000001418A7498
extern const unsigned long long g_0000000141577F10;   // 0x0000000141577F10
bool sub_0000000140711C50(Element_1406FDCD0* pJoint, World_1406FCF10* pWorld, const Def_1406FCF10* pDef);   // 0x0000000140711C50

// Makes a joint between two bodies of a world and returns its handle, or the empty one when a handle is stale.
// 0x00000001406FCF10
unsigned long long sub_00000001406FCF10(unsigned short nWorld, const Def_1406FCF10* pDef)
{
    if (0x800 > nWorld)
    {
        World_1406FCF10* const pWorld = reinterpret_cast<World_1406FCF10*>(g_00000001418A7498[nWorld]);
        if (pWorld && !pWorld->nLocked && pDef->tFirst.nWorld == pWorld->nWorld && pDef->tSecond.nWorld == pWorld->nWorld)
        {
            const int nFirst = pDef->tFirst.nIndex;
            Index tSecond; tSecond.n = pDef->tSecond.nIndex;
            if (pWorld->IsBody((int)nFirst) && pWorld->IsBody((int)tSecond.n))
            if (pWorld->Same((int)nFirst, pDef->tFirst.nGeneration) && pWorld->Same((int)tSecond.n, pDef->tSecond.nGeneration))
            {
                IdPool_1406FDCD0* const pJoints = &pWorld->tJoints;
                const int nIndex = sub_00000001406FDCD0(pJoints);
                if (nIndex != -1)
                {
                    if (!sub_0000000140711C50(&At(pJoints->pElements, nIndex), pWorld, pDef))
                        pJoints->Free(nIndex);
                    else
                        return (((unsigned long long)At(pJoints->pElements, nIndex).nGeneration | ((unsigned long long)nWorld << 16)) << 32) | (unsigned int)nIndex;
                }
            }
        }
    }
    return g_0000000141577F10;
}
