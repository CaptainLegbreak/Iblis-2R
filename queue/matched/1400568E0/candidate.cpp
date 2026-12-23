// A global's dynamic initializer (stands for the compiler's ??__E symbol, which match.py cannot mark): constructs the
// two 12-byte vectors with sub_00000001403264A0 (the compiler's vector constructor iterator, inlined), sets both to
// zero, then registers the global's destructor sub_00000001415D8180 with atexit.
void sub_00000001403264A0(void* pObject);   // 0x00000001403264A0
// iblis: differs this unit's own view of the types; same registers and sizes
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415D8180();   // 0x00000001415D8180

struct Vector_1400568E0
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08
};
struct AlignedVec3;
extern const AlignedVec3 g_0000000142621B70;   // 0x0000000142621B70
// iblis: differs this unit's own view of the types; same registers and sizes

// non-original: the compiler's `vector constructor iterator' (??_H), written out so it inlines here as in ??__E
inline void VectorConstructorIterator(void* pArray, unsigned long long nSize, unsigned long long nCount, void (*pfnCtor)(void*))
{
    while (nCount-- > 0)
    {
        pfnCtor(pArray);
        pArray = (char*)pArray + nSize;
    }
}

inline void Set_1400568E0(Vector_1400568E0* pItems, const Vector_1400568E0& tFirst, const Vector_1400568E0& tSecond)
{
    VectorConstructorIterator(pItems, sizeof(Vector_1400568E0), 2, sub_00000001403264A0);
    pItems[0] = tFirst;
    pItems[1] = tSecond;
}

// 0x00000001400568E0
void sub_00000001400568E0()
{
    Vector_1400568E0 tZero = { 0.0f, 0.0f, 0.0f };
    Set_1400568E0((Vector_1400568E0*)&g_0000000142621B70, tZero, tZero);
    atexit(sub_00000001415D8180);
}
