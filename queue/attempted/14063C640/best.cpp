inline void* operator new(unsigned long long, void* p) { return p; }
inline void operator delete(void*, void*) {}

struct Key_14063C640 {
    unsigned long long a;
    unsigned long long b;
};

struct Vec_14063C640 {
    void* pAlloc;
    void* pFirst;
    void* pLast;
    void* pEnd;
    void MoveFrom(Vec_14063C640& o)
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

struct Elem_14063C640 {
    Key_14063C640 key;
    int n;
    Vec_14063C640 vec;
};

// 0x000000014063C640
Elem_14063C640* sub_000000014063C640(void* pAl, Elem_14063C640* first, Elem_14063C640* last, Elem_14063C640* dest)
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
