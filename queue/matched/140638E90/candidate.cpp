struct IAllocator_14053D7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
void sub_00000001406435A0(void* pHandle);   // 0x00000001406435A0
// iblis: differs the handle is passed in rcx (the caller loads it there and tests it before the call); the void() declarations elsewhere leave it out

struct Element_140638E90
{
    char aData[0xB0];
    void* pHandle;                      // 0xB0
    char aUnkB8[0x08];

    ~Element_140638E90()
    {
        if (pHandle)
            sub_00000001406435A0(pHandle);
    }
};

struct Vector_140638E90
{
    Element_140638E90* pFirst;          // 0x00
    Element_140638E90* pLast;           // 0x08
    Element_140638E90* pEnd;            // 0x10
};

// Destroys every element, frees the storage and leaves the vector empty.
// 0x0000000140638E90
void sub_0000000140638E90(Vector_140638E90* pThis)
{
    if (pThis->pFirst)
    {
        Element_140638E90* pLast = pThis->pLast;
        for (Element_140638E90* p = pThis->pFirst; p != pLast; ++p)
            p->~Element_140638E90();
        Element_140638E90* pStorage = pThis->pFirst;
        if (pStorage)
            sub_00000001406DC3E0()->Free(pStorage);
        pThis->pFirst = 0;
        pThis->pLast = 0;
        pThis->pEnd = 0;
    }
}
