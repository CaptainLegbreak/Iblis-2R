// Takes a pointer off a queue: straight from the back when it is the last one, otherwise by searching from the back.
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" void _ReadWriteBarrier();
template<class T> struct Atomic
{
    T tValue;

    __forceinline operator T() const
    {
        _ReadWriteBarrier();
        const T t = tValue;
        _ReadWriteBarrier();
        return t;
    }
};
extern Atomic<long long> g_0000000141EBD620;   // 0x0000000141EBD620

struct Deque_14057E890;
struct DequeIterator_14057E890
{
    Deque_14057E890* pDeque;                // 0x00
    unsigned long long nOffset;             // 0x08

    void*& operator*() const;
    DequeIterator_14057E890& operator+=(unsigned long long nCount) { nOffset += nCount; return *this; }
    DequeIterator_14057E890& operator-=(unsigned long long nCount) { nOffset -= nCount; return *this; }
    DequeIterator_14057E890 operator+(unsigned long long nCount) const { DequeIterator_14057E890 t = *this; t += nCount; return t; }
    DequeIterator_14057E890 operator-(unsigned long long nCount) const { DequeIterator_14057E890 t = *this; t -= nCount; return t; }
};
struct Deque_14057E890
{
    void*** ppMap;                          // 0x00
    unsigned long long nMapSize;            // 0x08
    unsigned long long nOffset;             // 0x10
    unsigned long long nSize;               // 0x18

    void*& At(unsigned long long nOff)
    {
        return ppMap[(nOff / 8) & (nMapSize - 1)][nOff % 8];
    }
    DequeIterator_14057E890 begin() { return { this, nOffset }; }
    DequeIterator_14057E890 end() { return { this, nOffset + nSize }; }
    void*& back() { return At(nOffset + nSize - 1); }
    void pop_back() { --nSize; }
    DequeIterator_14057E890 Erase(DequeIterator_14057E890 tFirst, DequeIterator_14057E890 tLast);   // 0x000000014057E890
    DequeIterator_14057E890 Erase(DequeIterator_14057E890 tWhere) { return Erase(tWhere, tWhere + 1); }
};
inline void*& DequeIterator_14057E890::operator*() const { return pDeque->ppMap[(nOffset >> 3) & (pDeque->nMapSize - 1)][nOffset & 7]; }

struct Reverse_1
{
    DequeIterator_14057E890 it;
    explicit Reverse_1(DequeIterator_14057E890 t) : it(t) {}
    void*& operator*() const { DequeIterator_14057E890 t = it; return *(t -= 1); }
    Reverse_1& operator++() { it -= 1; return *this; }
    bool operator!=(const Reverse_1& o) const { return it.nOffset != o.it.nOffset; }
    bool operator==(const Reverse_1& o) const { return it.nOffset == o.it.nOffset; }
    DequeIterator_14057E890 base() const { return it; }
};
struct Owner_14131BE60
{
    char unk0x00[0x18];
    Deque_14057E890 tQueue;                 // 0x18
};

// 0x000000014131BE60
void sub_000000014131BE60(Owner_14131BE60* pThis, void* pItem)
{
    if (g_0000000141EBD620)
        GetCurrentThreadId();
    Deque_14057E890& tQueue = pThis->tQueue;
    if (tQueue.back() != pItem)
    {
        for (DequeIterator_14057E890 it = tQueue.end(); it.nOffset != tQueue.nOffset; it -= 1)
        {
            if (*(it - 1) == pItem)
            {
                tQueue.Erase(it - 1);
                return;
            }
        }
    }
    else
        tQueue.pop_back();
}
