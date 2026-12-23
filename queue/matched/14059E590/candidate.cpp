// Move constructor: copies the leading 0x50 bytes, moves the one-slot small vector at 0x50 with
// sub_00000001401EBDB0, then copies the value at 0x70 and the two bytes at 0x78.
struct Block_14059E590
{
    unsigned char aData[0x50];
};

struct Array_1401EBDB0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned long long aInline[1];          // 0x18

    Array_1401EBDB0(Array_1401EBDB0&& tOther);
};
void sub_00000001401EBDB0(Array_1401EBDB0* pThis, Array_1401EBDB0* pOther);   // 0x00000001401EBDB0

inline Array_1401EBDB0::Array_1401EBDB0(Array_1401EBDB0&& tOther)
{
    pData = aInline;
    nSize = 0;
    nCapacity = 0x8000000000000001ULL;
    sub_00000001401EBDB0(this, &tOther);
}

inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

struct Object_14059E590
{
    Block_14059E590 tBlock;                 // 0x00
    Array_1401EBDB0 tVector;          // 0x50
    unsigned long long nValue70;            // 0x70
    unsigned char nValue78;                 // 0x78
    unsigned char nValue79;                 // 0x79
};

// 0x000000014059E590
Object_14059E590* sub_000000014059E590(Object_14059E590* pThis, Object_14059E590* pOther)
{
    pThis->tBlock = pOther->tBlock;
    new (&pThis->tVector) Array_1401EBDB0(static_cast<Array_1401EBDB0&&>(pOther->tVector));
    pThis->nValue70 = pOther->nValue70;
    pThis->nValue78 = pOther->nValue78;
    pThis->nValue79 = pOther->nValue79;
    return pThis;
}
