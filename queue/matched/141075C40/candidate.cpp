struct Deletable_141075C40 { virtual void Destroy(int nFlags); };
union Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0* pObject);   // 0x000000014005EF70

// A callable kept in place, or on the heap when the low bit is set.
struct Function_141075C40
{
    unsigned long long nTagged;      // 0x00
    char aInline[0x20];

    __forceinline Deletable_141075C40* Get()
    {
        return (*(unsigned char*)&nTagged & 1) ? (Deletable_141075C40*)(nTagged & ~1ull) : (Deletable_141075C40*)this;
    }
    __forceinline void Clear()
    {
        Deletable_141075C40* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct Object_141075C40
{
    void* pVtbl;                     // 0x00
    Function_141075C40 tFunction;    // 0x08
    long long nLimit;                // 0x30
    long long nCount;                // 0x38
    bool bFlag;                      // 0x40
};

// Drops the callable and puts the limits back to none.
// 0x0000000141075C40
void sub_0000000141075C40(Object_141075C40* pThis)
{
    pThis->tFunction.Clear();
    pThis->bFlag = false;
    pThis->nLimit = 0x7FFFFFFFFFFFFFFFll;
    pThis->nCount = 0;
}
