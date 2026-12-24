// EnTT: basic_registry::clear<Component>: tells the destroy delegates about every entity, last first, then empties the set.
void* sub_000000014066B4D0();   // 0x000000014066B4D0

class Pool_140175610;
struct Registry_140175610
{
    Pool_140175610& Assure();   // 0x0000000140175610
};

struct PackedVector_140588C20
{
    unsigned int* pBegin;           // 0x00
    unsigned int* pEnd;             // 0x08
    unsigned int* pCapacity;        // 0x10
};
struct Iterator_140588C20
{
    const PackedVector_140588C20* pPacked;  // 0x00
    long long nOffset;                      // 0x08
    Iterator_140588C20(const PackedVector_140588C20* p, long long n) : pPacked(p), nOffset(n) {}
    unsigned int operator*() const { return pPacked->pBegin[nOffset - 1]; }
    Iterator_140588C20& operator++() { --nOffset; return *this; }
    bool operator!=(const Iterator_140588C20& t) const { return t.nOffset != nOffset; }
};
struct SparseSet_140588C20
{
    void Erase(Iterator_140588C20 tFirst, Iterator_140588C20 tLast);   // 0x0000000140588C20
};

struct Delegate_1404956A0
{
    void (*pFn)(const void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    const void* pInstance;                  // 0x08
};

struct Storage_1404956A0
{
    void* pVtbl;                            // 0x00
    void* aSparse[3];                       // 0x08
    PackedVector_140588C20 tPacked;         // 0x20
    void* aOnConstruct[3];                  // 0x38
    Delegate_1404956A0* pDestroyBegin;      // 0x50
    Delegate_1404956A0* pDestroyEnd;        // 0x58

    Iterator_140588C20 begin() const { return Iterator_140588C20(&tPacked, tPacked.pEnd - tPacked.pBegin); }
    Iterator_140588C20 end() const { return Iterator_140588C20(&tPacked, 0); }
    void Remove(void* pRegistry, Iterator_140588C20 tFirst, Iterator_140588C20 tLast)
    {
        if (pDestroyBegin != pDestroyEnd)
        {
            for (Iterator_140588C20 tPos = tFirst; tPos != tLast; ++tPos)
            {
                const unsigned int nEntity = *tPos;
                Delegate_1404956A0* const pLast = pDestroyEnd;
                for (Delegate_1404956A0* p = pDestroyBegin; p != pLast; ++p)
                    p->pFn(p->pInstance, pRegistry, nEntity);
            }
        }
        reinterpret_cast<SparseSet_140588C20*>(this)->Erase(tFirst, tLast);
    }
};

// 0x00000001404956A0
void sub_00000001404956A0()
{
    void* pRegistry = sub_000000014066B4D0();
    Storage_1404956A0& tPool = reinterpret_cast<Storage_1404956A0&>(static_cast<Registry_140175610*>(pRegistry)->Assure());
    const Iterator_140588C20 tFirst = tPool.begin();
    const Iterator_140588C20 tLast = tPool.end();
    tPool.Remove(pRegistry, tFirst, tLast);
}
