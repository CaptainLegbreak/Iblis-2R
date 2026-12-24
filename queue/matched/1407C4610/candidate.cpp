struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Object_140548490;
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0
void sub_0000000140548490(Object_140548490* pFirst, Object_140548490* pLast);   // 0x0000000140548490

struct Object_140548490
{
    void* pData;                    // 0x00
    char aUnk08[0x8];
    long long nCapacity;            // 0x10 (negative: storage not owned)
    char aUnk18[0xC0 - 0x18];
    void* pHandle;                  // 0xC0
};

struct Vector_1407C4610
{
    Object_140548490* pFirst;              // 0x00
    Object_140548490* pLast;               // 0x08
    Object_140548490* pEnd;                // 0x10
};

// Swaps in a new array: destroys and frees the old elements, then points at the new storage.
// 0x00000001407C4610
void sub_00000001407C4610(Vector_1407C4610* pThis, Object_140548490* pNew, unsigned long long nSize, unsigned long long nCapacity)
{
    Object_140548490*& rFirst = pThis->pFirst;
    Object_140548490*& rLast = pThis->pLast;
    Object_140548490*& rEnd = pThis->pEnd;
    if (rFirst)
    {
        sub_0000000140548490(rFirst, rLast);
        void* pMemory = rFirst;
        if (pMemory)
            sub_000000014066C7B0()->Free(pMemory);
    }
    rFirst = pNew;
    rLast = pNew + nSize;
    rEnd = pNew + nCapacity;
}
