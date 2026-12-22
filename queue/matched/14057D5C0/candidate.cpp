struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Array_140956050
{
    unsigned int* pData;                    // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative while the inline values are used
};
void Assign(Array_140956050* pThis, Array_140956050* pOther);   // 0x000000014024D5D0

struct InlineArray_14057D5C0 : Array_140956050
{
    unsigned int aInline[8];                // 0x18

    InlineArray_14057D5C0(InlineArray_14057D5C0&& tOther)
    {
        pData = aInline;
        nSize = 0;
        nCapacity = (long long)0x8000000000000004;
        Assign(this, &tOther);
    }
    void Free()
    {
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
            pData = nullptr;
        }
    }
    InlineArray_14057D5C0& operator=(InlineArray_14057D5C0&& tOther)
    {
        if (this != &tOther)
        {
            Free();
            Assign(this, &tOther);
        }
        return *this;
    }
    ~InlineArray_14057D5C0()
    {
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct Tree_14057F7B0;
void sub_000000014057F7B0(Tree_14057F7B0* pTree);   // 0x000000014057F7B0

struct TreeLinks_14057D5C0
{
    TreeLinks_14057D5C0** pRoot;            // 0x00, a node starts with its parent
    void* pFirst;                           // 0x08, the tree itself when empty
    void* pLast;                            // 0x10, the tree itself when empty
    void* p18;                              // 0x18
};

template <typename T> inline void Swap(T& a, T& b)
{
    T tTemp = a;
    a = b;
    b = tTemp;
}

struct Tree_14057D5C0
{
    TreeLinks_14057D5C0 tLinks;             // 0x00
    unsigned long long nSize;               // 0x20

    Tree_14057D5C0& operator=(Tree_14057D5C0&& tOther)
    {
        sub_000000014057F7B0((Tree_14057F7B0*)this);
        Swap(tLinks, tOther.tLinks);
        nSize = tOther.nSize;
        tOther.nSize = 0;
        if (nSize == 0)
        {
            tLinks.pLast = this;
            tLinks.pFirst = this;
        }
        else
        {
            *tLinks.pRoot = &tLinks;
        }
        tOther.tLinks.pLast = &tOther;
        tOther.tLinks.pFirst = &tOther;
        return *this;
    }
};

struct Point_14057D5C0
{
    float x;
    float y;
    float z;
};

struct Object_14057D5C0
{
    Point_14057D5C0 tPoint;                 // 0x00
    Tree_14057D5C0 tTree;                   // 0x10
    InlineArray_14057D5C0 tValues;          // 0x38
    bool b70;                               // 0x70
    int n74;                                // 0x74
    Point_14057D5C0 tPoint78;               // 0x78
};

// 0x000000014057D5C0
Object_14057D5C0* sub_000000014057D5C0(Object_14057D5C0* pThis, Object_14057D5C0* pOther)
{
    pThis->tPoint = pOther->tPoint;
    pThis->tTree = (Tree_14057D5C0&&)pOther->tTree;
    pThis->tValues = (InlineArray_14057D5C0&&)pOther->tValues;
    pThis->b70 = pOther->b70;
    pThis->n74 = pOther->n74;
    pThis->tPoint78 = pOther->tPoint78;
    return pThis;
}
