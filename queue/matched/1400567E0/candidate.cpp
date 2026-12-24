// A global's dynamic initializer (stands for the compiler's ??__E symbol, which match.py cannot mark): constructs the
// two 12-byte vectors with sub_00000001402DCFB0 (the compiler's vector constructor iterator, inlined), sets both to
// zero, then registers the global's destructor sub_0000000141549960 with atexit.
void sub_00000001402DCFB0(void* pObject);   // 0x00000001402DCFB0
// iblis: differs this unit's own view of the types; same registers and sizes
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141549960();   // 0x0000000141549960

struct Vector_1400567E0
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08
};
struct AlignedVec3;
extern const AlignedVec3 g_0000000142532010;   // 0x0000000142532010

// non-original: the compiler's `vector constructor iterator' (??_H), written out so it inlines here as in ??__E
inline void VectorConstructorIterator(void* pArray, unsigned long long nSize, unsigned long long nCount, void (*pfnCtor)(void*))
{
    while (nCount-- > 0)
    {
        pfnCtor(pArray);
        pArray = (char*)pArray + nSize;
    }
}

inline void Set_1400567E0(Vector_1400567E0* pItems, const Vector_1400567E0& tFirst, const Vector_1400567E0& tSecond)
{
    VectorConstructorIterator(pItems, sizeof(Vector_1400567E0), 2, sub_00000001402DCFB0);
    pItems[0] = tFirst;
    pItems[1] = tSecond;
}

// 0x00000001400567E0
void sub_00000001400567E0()
{
    Vector_1400567E0 tZero = { 0.0f, 0.0f, 0.0f };
    Set_1400567E0((Vector_1400567E0*)&g_0000000142532010, tZero, tZero);
    atexit(sub_0000000141549960);
}
