inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

void sub_0000000140E61910(void* pObject);   // 0x0000000140E61910

struct Entry_140954F20
{
    void* pObject;
    void (*pfnCallback)(void* pObject);
    Entry_140954F20(void* pObjectIn) : pObject(pObjectIn), pfnCallback(sub_0000000140E61910) {}
};

struct Array_140954F20;
bool sub_00000001407A5400(Array_140954F20* pArray, unsigned int nCapacity);   // 0x00000001407A5400
// iblis: differs this unit's own view of the types; same registers and sizes

struct Array_140954F20
{
    Entry_140954F20* pData;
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
        return sub_00000001407A5400(this, nNewCapacity);
    }
};

// 0x0000000140954F20
void sub_0000000140954F20(Array_140954F20* pArray, void* pObject)
{
    // non-original: a lambda around the body; its copies give the parameters the original's registers
    [&, pObject]() mutable
    {
        auto& pObject2 = pObject;
        unsigned int nIndex = pArray->nCount;
        if (nIndex >= pArray->nCapacity && !pArray->Grow(nIndex + 1))
            return;
        pArray->nCount = nIndex + 1;
        new (&pArray->pData[nIndex]) Entry_140954F20(pObject2);
    }();
}
