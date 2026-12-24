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
extern Atomic<long long> g_0000000141DCE268;   // 0x0000000141DCE268

struct Deque_14050FE80;
struct DequeIterator_14050FE80
{
    Deque_14050FE80* pDeque;                // 0x00
    unsigned long long nOffset;             // 0x08

    void*& operator*() const;
    DequeIterator_14050FE80& operator+=(unsigned long long nCount) { nOffset += nCount; return *this; }
    DequeIterator_14050FE80& operator-=(unsigned long long nCount) { nOffset -= nCount; return *this; }
    DequeIterator_14050FE80 operator+(unsigned long long nCount) const { DequeIterator_14050FE80 t = *this; t += nCount; return t; }
    DequeIterator_14050FE80 operator-(unsigned long long nCount) const { DequeIterator_14050FE80 t = *this; t -= nCount; return t; }
};
struct Deque_14050FE80
{
    void*** ppMap;                          // 0x00
    unsigned long long nMapSize;            // 0x08
    unsigned long long nOffset;             // 0x10
    unsigned long long nSize;               // 0x18

    void*& At(unsigned long long nOff)
    {
        return ppMap[(nOff / 8) & (nMapSize - 1)][nOff % 8];
    }
    DequeIterator_14050FE80 begin() { return { this, nOffset }; }
    DequeIterator_14050FE80 end() { return { this, nOffset + nSize }; }
    void*& back() { return At(nOffset + nSize - 1); }
    void pop_back() { --nSize; }
    DequeIterator_14050FE80 Erase(DequeIterator_14050FE80 tFirst, DequeIterator_14050FE80 tLast);   // 0x000000014050FE80
    DequeIterator_14050FE80 Erase(DequeIterator_14050FE80 tWhere) { return Erase(tWhere, tWhere + 1); }
};
inline void*& DequeIterator_14050FE80::operator*() const { return pDeque->ppMap[(nOffset >> 3) & (pDeque->nMapSize - 1)][nOffset & 7]; }

struct Reverse_1
{
    DequeIterator_14050FE80 it;
    explicit Reverse_1(DequeIterator_14050FE80 t) : it(t) {}
    void*& operator*() const { DequeIterator_14050FE80 t = it; return *(t -= 1); }
    Reverse_1& operator++() { it -= 1; return *this; }
    bool operator!=(const Reverse_1& o) const { return it.nOffset != o.it.nOffset; }
    bool operator==(const Reverse_1& o) const { return it.nOffset == o.it.nOffset; }
    DequeIterator_14050FE80 base() const { return it; }
};
struct Owner_1412958B0
{
    char unk0x00[0x18];
    Deque_14050FE80 tQueue;                 // 0x18
};

// 0x00000001412958B0
void sub_00000001412958B0(Owner_1412958B0* pThis, void* pItem)
{
    if (g_0000000141DCE268)
        GetCurrentThreadId();
    Deque_14050FE80& tQueue = pThis->tQueue;
    if (tQueue.back() != pItem)
    {
        for (DequeIterator_14050FE80 it = tQueue.end(); it.nOffset != tQueue.nOffset; it -= 1)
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
