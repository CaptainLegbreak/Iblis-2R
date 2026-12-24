struct Iface_14146A540 { virtual void v0(); virtual unsigned int v1(); };
struct Obj_14146A540 { void* vtbl; unsigned int nLimit; };

template <class T> inline bool IsLess_14146A540(const T& a, const T& b) { return a < b; }

// 0x000000014146A540
bool sub_000000014146A540(Obj_14146A540* p, Iface_14146A540* i)
{
    unsigned long long nIndex = i->v1();
    unsigned long long nLimit = p->nLimit;
    return IsLess_14146A540(nIndex, nLimit);
}
