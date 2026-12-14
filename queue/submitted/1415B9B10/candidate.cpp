struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Object_1415B9B10
{
    virtual void Destroy(int nFlags);
};

struct Array_1415B9B10
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10
};

extern Array_1415B9B10 g_0000000141D09758;   // 0x0000000141D09758
extern Array_1415B9B10 g_0000000141D09788;   // 0x0000000141D09788
extern Tagged14005F1C0 g_0000000141D097C0;   // 0x0000000141D097C0

inline void DestroySlot_1415B9B10(Tagged14005F1C0* pSlot)
{
    Object_1415B9B10* pObject;
    if (*(unsigned char*)pSlot & 1)
    {
        pObject = (Object_1415B9B10*)(pSlot->nValue & ~1ull);
        if (!pObject)
        {
            return;
        }
    }
    else
    {
        pObject = (Object_1415B9B10*)pSlot;
    }
    pObject->Destroy(0);
    sub_000000014005F1C0(pSlot);
}

inline void FreeArray_1415B9B10(Array_1415B9B10* pArray)
{
    if (pArray->nCapacity >= 0)
    {
        void* pData = pArray->pData;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        pAllocator->pVtbl->Free(pAllocator, pData);
    }
}

// Static destructor: destroys the tagged slot's object, then frees the two arrays' buffers (each unless borrowed).
// 0x00000001415B9B10
void sub_00000001415B9B10()
{
    DestroySlot_1415B9B10(&g_0000000141D097C0);
    FreeArray_1415B9B10(&g_0000000141D09788);
    FreeArray_1415B9B10(&g_0000000141D09758);
}
