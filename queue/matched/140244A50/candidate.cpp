struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005EF70(Tagged14005F1C0* pTagged); // 0x000000014005EF70
struct D2GridObject { virtual ~D2GridObject(); };
struct D2GridElement { Tagged14005F1C0 tagged; char storage[0x30 - 8]; };
struct D2GridVector { D2GridElement* pData; unsigned long long nSize; long long nCapacity; };
// 0x0000000140244A50
void sub_0000000140244A50(D2GridVector* pVector)
{
    D2GridElement* pEnd = pVector->pData + pVector->nSize;
    for (D2GridElement* pElement = pVector->pData; pElement != pEnd; ++pElement)
    {
        D2GridObject* pObject = pElement->tagged.bHeap ? reinterpret_cast<D2GridObject*>(pElement->tagged.nValue & ~1ull) : reinterpret_cast<D2GridObject*>(pElement);
        if (pObject)
        {
            pObject->~D2GridObject();
            sub_000000014005EF70(&pElement->tagged);
        }
    }
    if (pVector->nCapacity >= 0)
    {
        auto* pData = pVector->pData;
        sub_0000000140B3AC60()->Free(pData);
        pVector->pData = nullptr;
    }
}
