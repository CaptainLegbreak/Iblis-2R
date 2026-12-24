struct Deque_1404F96E0;

struct Iterator_1404F96E0
{
    Deque_1404F96E0* pDeque;            // 0x00
    unsigned long long nOffset;         // 0x08

    Iterator_1404F96E0() {}
    Iterator_1404F96E0(Deque_1404F96E0* p, unsigned long long n) : pDeque(p), nOffset(n) {}
    __forceinline void*& operator*() const;
    __forceinline Iterator_1404F96E0& operator++() { ++nOffset; return *this; }
    __forceinline bool operator!=(const Iterator_1404F96E0& tOther) const { return nOffset != tOther.nOffset; }
};

Iterator_1404F96E0* sub_000000014050FE80(Deque_1404F96E0* pDeque, Iterator_1404F96E0* pResult, Iterator_1404F96E0* pFirst, Iterator_1404F96E0* pLast);   // 0x000000014050FE80

// A queue of pointers in blocks of eight.
struct Deque_1404F96E0
{
    void*** ppBlocks;                   // 0x00
    unsigned long long nBlocks;         // 0x08
    unsigned long long nFirst;          // 0x10
    unsigned long long nSize;           // 0x18
};

__forceinline void*& Iterator_1404F96E0::operator*() const
{
    return pDeque->ppBlocks[(nOffset / 8) & (pDeque->nBlocks - 1)][nOffset % 8];
}

struct Unit
{
    int type;                           // 0x000
    char pad004[0xD4];
    void* p0D8;                         // 0x0D8
};

struct Owner_1404F96E0
{
    char pad000[0xFD0];
    Deque_1404F96E0 tQueue;             // 0xFD0
};

static __forceinline unsigned long long F(Deque_1404F96E0* p, unsigned long long n, unsigned long long e, void* v)
{
    unsigned long long r = n;
    while (n != e) { r = n; if (p->ppBlocks[(n / 8) & (p->nBlocks - 1)][n % 8] == v) return r; r = n + 1; n = r; }
    return r;
}
static __forceinline Iterator_1404F96E0 Next(Iterator_1404F96E0 t)
{
    ++t;
    return t;
}
static __forceinline Iterator_1404F96E0 EraseRange(Deque_1404F96E0* pDeque, Iterator_1404F96E0 tA, Iterator_1404F96E0 tB)
{
    Iterator_1404F96E0 tResult;
    sub_000000014050FE80(pDeque, &tResult, &tA, &tB);
    return tResult;
}
static __forceinline Iterator_1404F96E0 Erase_1404F96E0(Deque_1404F96E0* pDeque, Iterator_1404F96E0 tWhere)
{ return EraseRange(pDeque, tWhere, Next(tWhere)); }

// Takes a monster's entry out of the queue.
// 0x00000001404F96E0
void sub_00000001404F96E0(Owner_1404F96E0* pOwner, Unit* pUnit)
{
    if (!pUnit || pUnit->type != 1)
        return;
    void* v = pUnit->p0D8;
    Deque_1404F96E0* p = &pOwner->tQueue;
    unsigned long long e = p->nFirst + p->nSize;
    unsigned long long n = F(p, p->nFirst, e, v);
    Iterator_1404F96E0 tFound(p, n);
    if (tFound.nOffset != e)
        Erase_1404F96E0(p, tFound);
}
