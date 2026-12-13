struct Iface_1414F8B70 { virtual void v0(); virtual unsigned int v1(); };
struct Obj_1414F8B70 { void* vtbl; unsigned int nLimit; };

template <class T> inline bool IsLess_1414F8B70(const T& a, const T& b) { return a < b; }

// 0x00000001414F8B70
bool sub_00000001414F8B70(Obj_1414F8B70* p, Iface_1414F8B70* i)
{
    unsigned long long nIndex = i->v1();
    unsigned long long nLimit = p->nLimit;
    return IsLess_1414F8B70(nIndex, nLimit);
}
