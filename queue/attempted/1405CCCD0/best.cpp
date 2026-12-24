inline void* operator new(unsigned long long, void* p) { return p; }
inline void operator delete(void*, void*) {}

struct Key_1405CCCD0 {
    unsigned long long a;
    unsigned long long b;
};

struct Vec_1405CCCD0 {
    void* pAlloc;
    void* pFirst;
    void* pLast;
    void* pEnd;
    void MoveFrom(Vec_1405CCCD0& o)
    {
        pAlloc = o.pAlloc;
        pFirst = o.pFirst;
        pLast = o.pLast;
        void* e = o.pEnd;
        o.pFirst = 0;
        o.pLast = 0;
        pEnd = e;
        o.pEnd = 0;
    }
};

struct Elem_1405CCCD0 {
    Key_1405CCCD0 key;
    int n;
    Vec_1405CCCD0 vec;
};

// 0x00000001405CCCD0
Elem_1405CCCD0* sub_00000001405CCCD0(void* pAl, Elem_1405CCCD0* first, Elem_1405CCCD0* last, Elem_1405CCCD0* dest)
{
    for (; first != last; ++first)
    {
        dest->key = first->key;
        dest->n = first->n;
        dest->vec.MoveFrom(first->vec);
        ++dest;
    }
    return dest;
}
