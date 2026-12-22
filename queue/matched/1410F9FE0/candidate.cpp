struct Deletable_1410F9FE0 { virtual void Destroy(int nFlags); };
union Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0* pObject);   // 0x000000014005F1C0

// A callable kept in place, or on the heap when the low bit is set.
struct Function_1410F9FE0
{
    unsigned long long nTagged;      // 0x00
    char aInline[0x20];

    __forceinline Deletable_1410F9FE0* Get()
    {
        return (*(unsigned char*)&nTagged & 1) ? (Deletable_1410F9FE0*)(nTagged & ~1ull) : (Deletable_1410F9FE0*)this;
    }
    __forceinline void Clear()
    {
        Deletable_1410F9FE0* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct Object_1410F9FE0
{
    void* pVtbl;                     // 0x00
    Function_1410F9FE0 tFunction;    // 0x08
    long long nLimit;                // 0x30
    long long nCount;                // 0x38
    bool bFlag;                      // 0x40
};

// Drops the callable and puts the limits back to none.
// 0x00000001410F9FE0
void sub_00000001410F9FE0(Object_1410F9FE0* pThis)
{
    pThis->tFunction.Clear();
    pThis->bFlag = false;
    pThis->nLimit = 0x7FFFFFFFFFFFFFFFll;
    pThis->nCount = 0;
}
