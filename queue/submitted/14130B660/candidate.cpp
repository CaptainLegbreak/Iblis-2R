struct IStored_14130B660
{
    virtual ~IStored_14130B660();
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

struct List_14113B310;
struct Array_C2D740
{
    void PushBack();   // 0x000000014113B310
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// 0x000000014130B660
void sub_000000014130B660(void* pThis, Tagged14005F1C0* pStorage)
{
    ((Array_C2D740*)((List_14113B310*)((char*)pThis + 0xC0)))->PushBack();
    IStored_14130B660* pObject;
    if (pStorage->bHeap)
    {
        pObject = (IStored_14130B660*)(pStorage->nValue & ~1ull);
        if (pObject)
            goto destroy;
        return;
    }
    pObject = (IStored_14130B660*)pStorage;
destroy:
    pObject->~IStored_14130B660();
    sub_000000014005F1C0(pStorage);
}
