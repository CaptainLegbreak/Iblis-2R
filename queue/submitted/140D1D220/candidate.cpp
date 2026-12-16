struct IStored_140D1D220
{
    virtual ~IStored_140D1D220();
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// 0x0000000140D1D220
void sub_0000000140D1D220(void* pThis, Tagged14005F1C0* pStorage)
{
    IStored_140D1D220* pObject;
    if (pStorage->bHeap)
    {
        pObject = (IStored_140D1D220*)(pStorage->nValue & ~1ull);
        if (pObject)
            goto destroy;
        return;
    }
    pObject = (IStored_140D1D220*)pStorage;
destroy:
    pObject->~IStored_140D1D220();
    sub_000000014005F1C0(pStorage);
}
