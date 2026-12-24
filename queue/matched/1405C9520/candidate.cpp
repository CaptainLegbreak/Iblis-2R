struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
void Release(void* pHandle);   // 0x00000001405D3C30
// iblis: differs the handle is passed in rcx (the caller loads it there and tests it before the call); the void() declarations elsewhere leave it out

struct Element_1405C9520
{
    char aData[0xB0];
    void* pHandle;                      // 0xB0
    char aUnkB8[0x08];

    ~Element_1405C9520()
    {
        if (pHandle)
            Release(pHandle);
    }
};

struct Vector_1405C9520
{
    Element_1405C9520* pFirst;          // 0x00
    Element_1405C9520* pLast;           // 0x08
    Element_1405C9520* pEnd;            // 0x10
};

// Destroys every element, frees the storage and leaves the vector empty.
// 0x00000001405C9520
void sub_00000001405C9520(Vector_1405C9520* pThis)
{
    if (pThis->pFirst)
    {
        Element_1405C9520* pLast = pThis->pLast;
        for (Element_1405C9520* p = pThis->pFirst; p != pLast; ++p)
            p->~Element_1405C9520();
        Element_1405C9520* pStorage = pThis->pFirst;
        if (pStorage)
            sub_000000014066C7B0()->Free(pStorage);
        pThis->pFirst = 0;
        pThis->pLast = 0;
        pThis->pEnd = 0;
    }
}
