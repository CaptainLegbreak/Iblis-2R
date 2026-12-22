#include "D2R/Allocator.h"
#include <atomic>

struct Node_14113ACC0;
void sub_000000014113ACC0(void* pTree, Node_14113ACC0* pNode);   // 0x000000014113ACC0
void sub_00000001413A7E10(void* pThis);   // 0x00000001413A7E10
// iblis: differs called as the member's destructor, with the member alone
void sub_00000001414E3580(void* pThis);   // 0x00000001414E3580

// The game's shared_ptr control block.
struct RefCount_1414E11E0
{
    virtual ~RefCount_1414E11E0();
    virtual void Vf1();
    virtual void Destroy();                 // slot 2: destroys the object
    virtual void Delete();                  // slot 3: deletes this block
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C

    __forceinline void Release()
    {
        if (nUses.fetch_sub(1) == 1)
        {
            Destroy();
            if (nWeaks.fetch_sub(1) - 1 == 0)
                Delete();
        }
    }
};
struct SharedPtr_1414E11E0
{
    void* pObject;                          // 0x00
    RefCount_1414E11E0* pCount;             // 0x08

    __forceinline ~SharedPtr_1414E11E0() { if (pCount) pCount->Release(); }
};
struct Tree_1414E11E0
{
    Node_14113ACC0* pRoot;                  // 0x00
    char unk0x08[0x20];

    __forceinline ~Tree_1414E11E0() { sub_000000014113ACC0(this, pRoot); }
};
struct Flag_1414E11E0
{
    bool bSet;
    char unk0x01[0xF];

    __forceinline ~Flag_1414E11E0() { bSet = false; }
};
struct MemberA_1414E11E0
{
    char data[0x20];

    __forceinline ~MemberA_1414E11E0() { sub_00000001414E3580(this); }
};
struct MemberB_1414E11E0
{
    char data[0x20];

    __forceinline ~MemberB_1414E11E0() { sub_00000001413A7E10(this); }
};

struct Object_1414E11E0
{
    char unk0x00[0x20];
    Tree_1414E11E0 tTree;                   // 0x20
    SharedPtr_1414E11E0 tShared;            // 0x48 (its count at 0x50)
    char unk0x58[8];
    Flag_1414E11E0 tFlag;                   // 0x60
    MemberA_1414E11E0 t70;                  // 0x70
    MemberB_1414E11E0 t90;                  // 0x90
};

// makes the compiler emit the deleting destructor (a helper: not compared)
void Delete_1414E11E0(Object_1414E11E0* pObject)
{
    delete pObject;
}

// 0x00000001414E11E0 thunk vdtor:Object_1414E11E0
