// Picks one of two ints of the owner at +8 by a flag and passes it with the second argument.
struct Owner1412A29A0
{
    char unk0x000[0x178];
    int nValue178;   // +0x178
    int nValue17C;   // +0x17C
};

struct Obj1412A29A0
{
    void* pUnk0;              // +0x00
    Owner1412A29A0* pOwner;   // +0x08
};

struct OutStream_1410AA330;
OutStream_1410AA330* sub_00000001410AA330(OutStream_1410AA330* pStream, int nValue);   // 0x00000001410AA330

// 0x00000001412A29A0
void sub_00000001412A29A0(Obj1412A29A0* pThis, void* pTarget, void* pUnused, const bool* pFlag)
{
    int nValue = pThis->pOwner->nValue17C;
    if (*pFlag)
        nValue = pThis->pOwner->nValue178;
    sub_00000001410AA330((OutStream_1410AA330*)pTarget, nValue);
}
