struct DynArray;
void sub_000000014005CC40(DynArray* pArray);   // 0x000000014005CC40

struct DynArray
{
    void* pData;                            // 0x00
    __int64 nCount;                         // 0x08
    __int64 nCapacity;                      // 0x10

    DynArray() : pData(nullptr), nCount(0), nCapacity(0) {}
    ~DynArray() { sub_000000014005CC40(this); }
};

struct IHolder
{
    virtual void Destroy(int bFree);
    virtual void Write(DynArray* pOut);
};

// Optional value: the stored object lives inline, or on the heap when the low bit of the first word is set.
struct Tagged14005F1C0
{
    union
    {
        unsigned long long nValue;        // 0x00
        unsigned char bHeap : 1;          // 0x00
    };
};

void sub_000000014005EF70(Tagged14005F1C0* pHolder);   // 0x000000014005EF70

// Lets the held value write into a scratch array (then frees it), then destroys the value and releases the holder.
// 0x00000001412D92D0
void sub_00000001412D92D0(void* pUnused1, void* pUnused2, void* pUnused3, Tagged14005F1C0* pHolder)
{
    {
        DynArray tArray;
        IHolder* pWriter = pHolder->bHeap ? (IHolder*)(pHolder->nValue & ~1ull) : (IHolder*)pHolder;
        pWriter->Write(&tArray);
    }
    IHolder* pValue = pHolder->bHeap ? (IHolder*)(pHolder->nValue & ~1ull) : (IHolder*)pHolder;
    if (pValue)
    {
        pValue->Destroy(0);
        sub_000000014005EF70(pHolder);
    }
}
