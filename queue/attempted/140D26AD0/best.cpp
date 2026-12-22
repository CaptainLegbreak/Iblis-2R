// iblis: std:c++17
// Updates every entry of the keyed map: an entry whose object is still busy is updated with the argument, the keys of
// the others are collected, and those entries are then erased.
struct IAllocator_415AEB00;
struct AllocatorVtbl { void* slot0; void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long); void* slots[2]; void (*Free)(IAllocator_415AEB00*,void*); };
struct IAllocator_415AEB00 { AllocatorVtbl* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Array { unsigned char* data; unsigned long long size; unsigned long long capacity:63; unsigned long long notOwned:1; };

// Known code of a callee: like the image's link step, the compiler then knows it keeps no pointer to the array.
namespace Known_140266480
{
struct IAllocator_415AEB00;
struct AllocatorVtbl { void* slot0; void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long); void* slots[2]; void (*Free)(IAllocator_415AEB00*,void*); };
struct IAllocator_415AEB00 { AllocatorVtbl* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Array { unsigned char* data; unsigned long long size; unsigned long long capacity:63; unsigned long long notOwned:1; };
// Non-original explicit virtual-table view preserves the proven allocator ABI.
// 0x0000000140266480
static __declspec(noinline) void sub_0000000140266480(Array* self, unsigned long long required)
{
 if(required>self->capacity) {
  auto capacity=(self->capacity>>1)+self->capacity;
  if(capacity<required) capacity=required;
  self->capacity=capacity;
  auto a=sub_0000000140BB4BD0();
  auto data=static_cast<unsigned char*>(a->pVtbl->Alloc(a,capacity,16));
  auto out=data;
  for(auto p=self->data,end=p+self->size;p!=end;++p,++out) *out=*p;
  if(!self->notOwned) {
   auto old=self->data;
   auto alloc=sub_0000000140BB4BD0();
   alloc->pVtbl->Free(alloc,old);
  }
  self->data=data;
  self->notOwned=0;
 }
}

}

struct RBNode_140820CD0
{
    RBNode_140820CD0* pParent;      // 0x00
    RBNode_140820CD0* pLeft;        // 0x08
    RBNode_140820CD0* pRight;       // 0x10
    char nColor;                    // 0x18 (0 red, 1 black)
};
struct RBTree_140D27200
{
    RBNode_140820CD0* pRoot;                // 0x00
    RBNode_140820CD0* pLeftmost;            // 0x08
    RBNode_140820CD0* pRightmost;           // 0x10
    void* unk18;                            // 0x18
    unsigned long long nCount;              // 0x20
};
unsigned long long sub_0000000140D26E30(RBTree_140D27200* pTree, const unsigned char& nKey);   // 0x0000000140D26E30

inline RBNode_140820CD0* Next_140D26AD0(RBNode_140820CD0* pNode)
{
    if (pNode->pRight)
    {
        pNode = pNode->pRight;
        while (pNode->pLeft)
            pNode = pNode->pLeft;
    }
    else
    {
        RBNode_140820CD0* pParent = pNode->pParent;
        while (pNode == pParent->pRight)
        {
            pNode = pParent;
            pParent = pParent->pParent;
        }
        if (pNode->pRight != pParent)
            pNode = pParent;
    }
    return pNode;
}

struct List_140D26AD0 : Array
{
    List_140D26AD0()
    {
        data = nullptr;
        size = 0;
        capacity = 0;
        notOwned = 0;
    }
    void PushBack(const unsigned char& cValue)
    {
        const unsigned char* pValue = &cValue;
        unsigned long long nIndex = pValue - data;
        if (size == capacity)
            Known_140266480::sub_0000000140266480((Known_140266480::Array*)this, capacity + 1);
        if (nIndex < size)
            pValue = data + nIndex;
        data[size] = *pValue;
        ++size;
    }
};

struct Entry_140D26AD0
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void* IsBusy();                 // +0x40
    virtual void V09(); virtual void V10(); virtual void V11(); virtual void V12();
    virtual void V13(); virtual void V14(); virtual void V15();
    virtual void Update(void* pArg);        // +0x80
};

struct Pair_140D26AD0
{
    unsigned char nKey;                     // 0x00
    Entry_140D26AD0 tEntry;                 // 0x08
};
struct MapNode_140D26AD0 : RBNode_140820CD0
{
    Pair_140D26AD0 tValue;                  // 0x20
};

struct Owner_140D26AD0
{
    char unk0x00[0x48];
    RBTree_140D27200 tMap;                  // 0x48

    void Update(void* pArg);
};

// 0x0000000140D26AD0
void Owner_140D26AD0::Update(void* pArg)
{
    List_140D26AD0 tDone;
    for (RBNode_140820CD0* p = tMap.pLeftmost; p != (RBNode_140820CD0*)&tMap; p = Next_140D26AD0(p))
    {
        MapNode_140D26AD0* pNode = (MapNode_140D26AD0*)p;
        const unsigned char& nKey = pNode->tValue.nKey;
        if (pNode->tValue.tEntry.IsBusy())
            pNode->tValue.tEntry.Update(pArg);
        else
            tDone.PushBack(nKey);
    }
    for (unsigned char* p = tDone.data, *pEnd = tDone.data + tDone.size; p != pEnd; ++p)
        sub_0000000140D26E30(&tMap, *p);
    if (!tDone.notOwned)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        pAllocator->pVtbl->Free(pAllocator, tDone.data);
    }
}
