// Picks one of two ints of the owner at +8 by a flag and passes it with the second argument.
struct Owner141328F50
{
    char unk0x000[0x178];
    int nValue178;   // +0x178
    int nValue17C;   // +0x17C
};

struct Obj141328F50
{
    void* pUnk0;              // +0x00
    Owner141328F50* pOwner;   // +0x08
};

struct OutStream_1407C1EE0;
OutStream_1407C1EE0* sub_00000001407C1EE0(OutStream_1407C1EE0* pStream, int nValue);   // 0x00000001407C1EE0

// 0x0000000141328F50
void sub_0000000141328F50(Obj141328F50* pThis, void* pTarget, void* pUnused, const bool* pFlag)
{
    int nValue = pThis->pOwner->nValue17C;
    if (*pFlag)
        nValue = pThis->pOwner->nValue178;
    sub_00000001407C1EE0((OutStream_1407C1EE0*)pTarget, nValue);
}
