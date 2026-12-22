inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

void sub_0000000140EE5BE0(void* pObject);   // 0x0000000140EE5BE0

struct Entry_1409C7B30
{
    void* pObject;
    void (*pfnCallback)(void* pObject);
    Entry_1409C7B30(void* pObjectIn) : pObject(pObjectIn), pfnCallback(sub_0000000140EE5BE0) {}
};

struct Array_1409C7B30;
bool sub_0000000140816520(Array_1409C7B30* pArray, unsigned int nCapacity);   // 0x0000000140816520
// iblis: differs this unit's own view of the types; same registers and sizes

struct Array_1409C7B30
{
    Entry_1409C7B30* pData;
    unsigned int nCount;
    unsigned int nCapacity;

    bool Grow(unsigned int nSize)
    {
        unsigned int nNewCapacity;
        if (nSize == 0)
            nNewCapacity = nSize + 8;
        else
        {
            nNewCapacity = nSize + 8 + nSize / 2;
            if (nNewCapacity < nSize)
                return false;
        }
        return sub_0000000140816520(this, nNewCapacity);
    }
};

// 0x00000001409C7B30
void sub_00000001409C7B30(Array_1409C7B30* pArray, void* pObject)
{
    // non-original: a lambda around the body; its copies give the parameters the original's registers
    [&, pObject]() mutable
    {
        auto& pObject2 = pObject;
        unsigned int nIndex = pArray->nCount;
        if (nIndex >= pArray->nCapacity && !pArray->Grow(nIndex + 1))
            return;
        pArray->nCount = nIndex + 1;
        new (&pArray->pData[nIndex]) Entry_1409C7B30(pObject2);
    }();
}
