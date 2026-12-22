// EnTT: basic_registry::clear<Component>: tells the destroy delegates about every entity, last first, then empties the set.
void* sub_00000001406DB100();   // 0x00000001406DB100

class Pool_1401B2F60;
struct Registry_1401B2F60
{
    Pool_1401B2F60& Assure();   // 0x00000001401B2F60
};

struct PackedVector_1405F7A50
{
    unsigned int* pBegin;           // 0x00
    unsigned int* pEnd;             // 0x08
    unsigned int* pCapacity;        // 0x10
};
struct Iterator_1405F7A50
{
    const PackedVector_1405F7A50* pPacked;  // 0x00
    long long nOffset;                      // 0x08
    Iterator_1405F7A50(const PackedVector_1405F7A50* p, long long n) : pPacked(p), nOffset(n) {}
    unsigned int operator*() const { return pPacked->pBegin[nOffset - 1]; }
    Iterator_1405F7A50& operator++() { --nOffset; return *this; }
    bool operator!=(const Iterator_1405F7A50& t) const { return t.nOffset != nOffset; }
};
struct SparseSet_1405F7A50
{
    void Erase(Iterator_1405F7A50 tFirst, Iterator_1405F7A50 tLast);   // 0x00000001405F7A50
};

struct Delegate_1404E1E80
{
    void (*pFn)(const void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    const void* pInstance;                  // 0x08
};

struct Storage_1404E1E80
{
    void* pVtbl;                            // 0x00
    void* aSparse[3];                       // 0x08
    PackedVector_1405F7A50 tPacked;         // 0x20
    void* aOnConstruct[3];                  // 0x38
    Delegate_1404E1E80* pDestroyBegin;      // 0x50
    Delegate_1404E1E80* pDestroyEnd;        // 0x58

    Iterator_1405F7A50 begin() const { return Iterator_1405F7A50(&tPacked, tPacked.pEnd - tPacked.pBegin); }
    Iterator_1405F7A50 end() const { return Iterator_1405F7A50(&tPacked, 0); }
    void Remove(void* pRegistry, Iterator_1405F7A50 tFirst, Iterator_1405F7A50 tLast)
    {
        if (pDestroyBegin != pDestroyEnd)
        {
            for (Iterator_1405F7A50 tPos = tFirst; tPos != tLast; ++tPos)
            {
                const unsigned int nEntity = *tPos;
                Delegate_1404E1E80* const pLast = pDestroyEnd;
                for (Delegate_1404E1E80* p = pDestroyBegin; p != pLast; ++p)
                    p->pFn(p->pInstance, pRegistry, nEntity);
            }
        }
        reinterpret_cast<SparseSet_1405F7A50*>(this)->Erase(tFirst, tLast);
    }
};

// 0x00000001404E1E80
void sub_00000001404E1E80()
{
    void* pRegistry = sub_00000001406DB100();
    Storage_1404E1E80& tPool = reinterpret_cast<Storage_1404E1E80&>(static_cast<Registry_1401B2F60*>(pRegistry)->Assure());
    const Iterator_1405F7A50 tFirst = tPool.begin();
    const Iterator_1405F7A50 tLast = tPool.end();
    tPool.Remove(pRegistry, tFirst, tLast);
}
