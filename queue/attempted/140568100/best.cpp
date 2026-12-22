struct Deque_140568100;

struct Iterator_140568100
{
    Deque_140568100* pDeque;            // 0x00
    unsigned long long nOffset;         // 0x08

    Iterator_140568100() {}
    Iterator_140568100(Deque_140568100* p, unsigned long long n) : pDeque(p), nOffset(n) {}
    __forceinline void*& operator*() const;
    __forceinline Iterator_140568100& operator++() { ++nOffset; return *this; }
    __forceinline bool operator!=(const Iterator_140568100& tOther) const { return nOffset != tOther.nOffset; }
};

Iterator_140568100* sub_000000014057E890(Deque_140568100* pDeque, Iterator_140568100* pResult, Iterator_140568100* pFirst, Iterator_140568100* pLast);   // 0x000000014057E890

// A queue of pointers in blocks of eight.
struct Deque_140568100
{
    void*** ppBlocks;                   // 0x00
    unsigned long long nBlocks;         // 0x08
    unsigned long long nFirst;          // 0x10
    unsigned long long nSize;           // 0x18
};

__forceinline void*& Iterator_140568100::operator*() const
{
    return pDeque->ppBlocks[(nOffset / 8) & (pDeque->nBlocks - 1)][nOffset % 8];
}

struct Unit
{
    int type;                           // 0x000
    char pad004[0xD4];
    void* p0D8;                         // 0x0D8
};

struct Owner_140568100
{
    char pad000[0xFD0];
    Deque_140568100 tQueue;             // 0xFD0
};

static __forceinline unsigned long long F(Deque_140568100* p, unsigned long long n, unsigned long long e, void* v)
{
    unsigned long long r = n;
    while (n != e) { r = n; if (p->ppBlocks[(n / 8) & (p->nBlocks - 1)][n % 8] == v) return r; r = n + 1; n = r; }
    return r;
}
static __forceinline Iterator_140568100 Next(Iterator_140568100 t)
{
    ++t;
    return t;
}
static __forceinline Iterator_140568100 EraseRange(Deque_140568100* pDeque, Iterator_140568100 tA, Iterator_140568100 tB)
{
    Iterator_140568100 tResult;
    sub_000000014057E890(pDeque, &tResult, &tA, &tB);
    return tResult;
}
static __forceinline Iterator_140568100 Erase_140568100(Deque_140568100* pDeque, Iterator_140568100 tWhere)
{ return EraseRange(pDeque, tWhere, Next(tWhere)); }

// Takes a monster's entry out of the queue.
// 0x0000000140568100
void sub_0000000140568100(Owner_140568100* pOwner, Unit* pUnit)
{
    if (!pUnit || pUnit->type != 1)
        return;
    void* v = pUnit->p0D8;
    Deque_140568100* p = &pOwner->tQueue;
    unsigned long long e = p->nFirst + p->nSize;
    unsigned long long n = F(p, p->nFirst, e, v);
    Iterator_140568100 tFound(p, n);
    if (tFound.nOffset != e)
        Erase_140568100(p, tFound);
}
