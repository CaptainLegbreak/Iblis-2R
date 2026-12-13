struct Deletable_1410F9FE0 { virtual void Destroy(int nFlags); };
void sub_000000014005F1C0(void* pObject);   // 0x000000014005F1C0

struct Object_1410F9FE0
{
    void* pVtbl;                     // 0x00
    unsigned long long nTagged;      // 0x08
    char _unk0x10[0x20];
    long long nLimit;                // 0x30
    long long nCount;                // 0x38
    bool bFlag;                      // 0x40
};

// 0x00000001410F9FE0
void sub_00000001410F9FE0(Object_1410F9FE0* pThis)
{
    Deletable_1410F9FE0* pObject;
    if (pThis->nTagged & 1)
        pObject = (Deletable_1410F9FE0*)(pThis->nTagged & ~1ull);
    else
        pObject = (Deletable_1410F9FE0*)&pThis->nTagged;
    if (pObject)
    {
        pObject->Destroy(0);
        sub_000000014005F1C0(&pThis->nTagged);
    }
    pThis->bFlag = false;
    pThis->nLimit = 0x7FFFFFFFFFFFFFFFll;
    pThis->nCount = 0;
}
