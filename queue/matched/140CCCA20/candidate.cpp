extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
class Heap_140156FF0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
void sub_0000000140063C80(void* pMemory, int nSize);   // 0x0000000140063C80
// iblis: differs the definition is recovered as void(); the sized delete takes the memory and its size
void sub_00000001405FEA90(void* pThis);   // 0x00000001405FEA90
// iblis: differs the base Widget_1405FEA90 destructor, called here as a plain function on the object
struct sub_000000014005CC00_Handle;
void sub_000000014005CC00(sub_000000014005CC00_Handle* pThis);   // 0x000000014005CC00

struct String_140CCCA20
{
    char aData[0x28];

    ~String_140CCCA20() { sub_000000014005CC00((sub_000000014005CC00_Handle*)this); }
};

struct Vector_140CCCA20
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: the storage is not owned

    ~Vector_140CCCA20()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Node_140CD0C40
{
    void* p00;
    Node_140CD0C40* pRight;                 // 0x08
    Node_140CD0C40* pLeft;                  // 0x10
};
void sub_0000000140CD0BF0(void* pTree, Node_140CD0C40* pNode);   // 0x0000000140CD0BF0
void sub_0000000140CD0C40(void* pAllocator, Node_140CD0C40* pNode);   // 0x0000000140CD0C40

struct Tree_140CCCA20
{
    Node_140CD0C40* pRoot;                  // 0x00
    char aUnk08[0x28];

    ~Tree_140CCCA20()
    {
        Node_140CD0C40* pNode = pRoot;
        while (pNode)
        {
            sub_0000000140CD0BF0(this, pNode->pRight);
            Node_140CD0C40* pNext = pNode->pLeft;
            sub_0000000140CD0C40(nullptr, pNode);
            pNode = pNext;
        }
    }
};

struct RefCount_140CCCA20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

struct Shared_140CCCA20
{
    void* pObject;                          // 0x00
    RefCount_140CCCA20* pRefCount;          // 0x08

    ~Shared_140CCCA20()
    {
        RefCount_140CCCA20* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

struct Base_140CCCA20
{
    char aUnk000[0x1B0];
    ~Base_140CCCA20() { sub_00000001405FEA90(this); }
};

struct Object_140CCCA20 : Base_140CCCA20
{
    String_140CCCA20 aFirst[3];             // 0x1B0
    char aUnk228[0x250 - 0x228];
    String_140CCCA20 aSecond[5];            // 0x250
    char aUnk318[0x340 - 0x318];
    Shared_140CCCA20 tShared;               // 0x340
    Vector_140CCCA20 tItems;                // 0x350
    char aUnk368[0x470 - 0x368];
    Tree_140CCCA20 tTree;                   // 0x470
};

// Scalar deleting destructor (compiler-made in the original): frees the tree, the vector, the shared reference and two
// arrays of strings, runs the base destructor, then frees when bit 0 of the flags is set.
// 0x0000000140CCCA20
void* sub_0000000140CCCA20(Object_140CCCA20* pObject, unsigned int nFlags)
{
    pObject->~Object_140CCCA20();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_140156FF0*)((char*)&g_0000000141998D18))->Free(pObject);
        else
            sub_0000000140063C80(pObject, 0x4A0);
    }
    return pObject;
}
