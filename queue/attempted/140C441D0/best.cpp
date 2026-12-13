inline void* operator new(unsigned long long, void* p) { return p; }
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014178F9D0[];   // 0x000000014178F9D0
void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
void* sub_000000014008D6F0(void* pTo, const void* pFrom);   // 0x000000014008D6F0
void sub_000000014005D000(void* p);   // 0x000000014005D000

struct Buf
{
    const void* pData;
    unsigned long long nSize;
    char aRest[0x18];
    Buf(const Buf& o) { sub_000000014005CDA0(this, o.pData, o.nSize); }
    ~Buf() { sub_000000014005D000(this); }
};
struct Val
{
    char a[8];
    Val(const Val& o) { sub_000000014008D6F0(this, &o); }
};
struct Callable
{
    void** pVtbl;
    Buf buf;
    Val val;
    Callable(const Callable& o) : pVtbl(g_0000000141717548), buf(o.buf), val(o.val) { pVtbl = g_000000014178F9D0; }
};

// 0x0000000140C441D0
Callable* sub_0000000140C441D0(const Callable* pThis, void* pWhere)
{
    return new (pWhere) Callable(*pThis);
}
