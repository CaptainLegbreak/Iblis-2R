struct IStored_140C9A610
{
    virtual ~IStored_140C9A610();
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// 0x0000000140C9A610
void sub_0000000140C9A610(void* pThis, Tagged14005F1C0* pStorage)
{
    IStored_140C9A610* pObject;
    if (pStorage->bHeap)
    {
        pObject = (IStored_140C9A610*)(pStorage->nValue & ~1ull);
        if (pObject)
            goto destroy;
        return;
    }
    pObject = (IStored_140C9A610*)pStorage;
destroy:
    pObject->~IStored_140C9A610();
    sub_000000014005EF70(pStorage);
}
