struct alignas(16) Vec4 { float x, y, z, w; };
struct Pair140620010 { Vec4 a; Vec4 b; };
struct Obj140620010 { char pad0[0x60]; Pair140620010 m60; };

// 0x0000000140620010
void sub_0000000140620010(Obj140620010* pThis, const Pair140620010* pSrc)
{
    pThis->m60 = *pSrc;
}
