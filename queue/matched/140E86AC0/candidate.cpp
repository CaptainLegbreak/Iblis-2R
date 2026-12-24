extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchange)

struct Slot_140E86AC0
{
    void* pValue;                   // 0x00
    int nCount;                     // 0x08
};

struct Element_140E86AC0
{
    char _unk0x00[0x10];
};

void sub_0000000140E5F480(Element_140E86AC0* pElement);   // 0x0000000140E5F480
// iblis: differs this unit's own view of the types; same registers and sizes

struct Object_140E86AC0
{
    char _unk0x00[0x08];
    Slot_140E86AC0 aSlots[7];               // 0x08
    char aStorage[0x100 + 7];               // 0x78, 16 elements, aligned to 8 at run time
    char _unk0x17F[0x01];
    long volatile nLock;                    // 0x180
};

// Initialiser: clears the seven slot counts, constructs the 16 elements in the aligned storage, then releases the lock.
// 0x0000000140E86AC0
void sub_0000000140E86AC0(Object_140E86AC0* pThis)
{
    Element_140E86AC0* pFirst = reinterpret_cast<Element_140E86AC0*>((reinterpret_cast<unsigned long long>(pThis->aStorage) + 7) & ~7ull);
    auto& vRef = pThis->aSlots;
    for (int i = 0; i < 7; ++i)
        vRef[i].nCount = 0;
    Element_140E86AC0* pLast = pFirst + 16;
    for (Element_140E86AC0* pElement = pFirst; pElement != pLast; ++pElement)
        sub_0000000140E5F480(pElement);
    _InterlockedExchange(&pThis->nLock, 0);
}
