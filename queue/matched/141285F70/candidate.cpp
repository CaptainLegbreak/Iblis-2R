struct IStored_141285F70
{
    virtual ~IStored_141285F70();
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

struct List_1410B6CD0;
struct Array_C2D740
{
    void PushBack();   // 0x00000001410B6CD0
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// 0x0000000141285F70
void sub_0000000141285F70(void* pThis, Tagged14005F1C0* pStorage)
{
    ((Array_C2D740*)((List_1410B6CD0*)((char*)pThis + 0xC0)))->PushBack();
    IStored_141285F70* pObject;
    if (pStorage->bHeap)
    {
        pObject = (IStored_141285F70*)(pStorage->nValue & ~1ull);
        if (pObject)
            goto destroy;
        return;
    }
    pObject = (IStored_141285F70*)pStorage;
destroy:
    pObject->~IStored_141285F70();
    sub_000000014005EF70(pStorage);
}
