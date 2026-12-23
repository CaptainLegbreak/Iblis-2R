extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
class Heap_14018B6C0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* pMemory);
};
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
void sub_000000014005F410(void* pMemory, int nSize);   // 0x000000014005F410
// iblis: differs the definition is recovered as void(); the sized delete takes the memory and its size
void sub_000000014066E3D0(void* pThis);   // 0x000000014066E3D0
// iblis: differs the base Widget_14066E3D0 destructor, called here as a plain function on the object
struct sub_000000014005CBF0_Handle;
void sub_000000014005CBF0(sub_000000014005CBF0_Handle* pThis);   // 0x000000014005CBF0

struct String_140D507C0
{
    char aData[0x28];

    ~String_140D507C0() { sub_000000014005CBF0((sub_000000014005CBF0_Handle*)this); }
};

struct Vector_140D507C0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: the storage is not owned

    ~Vector_140D507C0()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Node_140D54EA0
{
    void* p00;
    Node_140D54EA0* pRight;                 // 0x08
    Node_140D54EA0* pLeft;                  // 0x10
};
void sub_0000000140D54E50(void* pTree, Node_140D54EA0* pNode);   // 0x0000000140D54E50
void sub_0000000140D54EA0(void* pAllocator, Node_140D54EA0* pNode);   // 0x0000000140D54EA0

struct Tree_140D507C0
{
    Node_140D54EA0* pRoot;                  // 0x00
    char aUnk08[0x28];

    ~Tree_140D507C0()
    {
        Node_140D54EA0* pNode = pRoot;
        while (pNode)
        {
            sub_0000000140D54E50(this, pNode->pRight);
            Node_140D54EA0* pNext = pNode->pLeft;
            sub_0000000140D54EA0(nullptr, pNode);
            pNode = pNext;
        }
    }
};

struct RefCount_140D507C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

struct Shared_140D507C0
{
    void* pObject;                          // 0x00
    RefCount_140D507C0* pRefCount;          // 0x08

    ~Shared_140D507C0()
    {
        RefCount_140D507C0* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

struct Base_140D507C0
{
    char aUnk000[0x1B0];
    ~Base_140D507C0() { sub_000000014066E3D0(this); }
};

struct Object_140D507C0 : Base_140D507C0
{
    String_140D507C0 aFirst[3];             // 0x1B0
    char aUnk228[0x250 - 0x228];
    String_140D507C0 aSecond[5];            // 0x250
    char aUnk318[0x340 - 0x318];
    Shared_140D507C0 tShared;               // 0x340
    Vector_140D507C0 tItems;                // 0x350
    char aUnk368[0x470 - 0x368];
    Tree_140D507C0 tTree;                   // 0x470
};

// Scalar deleting destructor (compiler-made in the original): frees the tree, the vector, the shared reference and two
// arrays of strings, runs the base destructor, then frees when bit 0 of the flags is set.
// 0x0000000140D507C0
void* sub_0000000140D507C0(Object_140D507C0* pObject, unsigned int nFlags)
{
    pObject->~Object_140D507C0();
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
            ((Heap_14018B6C0*)((char*)&g_0000000141A87F18))->Free(pObject);
        else
            sub_000000014005F410(pObject, 0x4A0);
    }
    return pObject;
}
