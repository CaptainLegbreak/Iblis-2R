#include "D2R/Allocator.h"
#include <atomic>

struct Node_1410B6680;
void sub_00000001410B6680(void* pTree, Node_1410B6680* pNode);   // 0x00000001410B6680
void sub_00000001413190D0(void* pThis);   // 0x00000001413190D0
// iblis: differs called as the member's destructor, with the member alone
void sub_0000000141454F50(void* pThis);   // 0x0000000141454F50

// The game's shared_ptr control block.
struct RefCount_141452BB0
{
    virtual ~RefCount_141452BB0();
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
struct SharedPtr_141452BB0
{
    void* pObject;                          // 0x00
    RefCount_141452BB0* pCount;             // 0x08

    __forceinline ~SharedPtr_141452BB0() { if (pCount) pCount->Release(); }
};
struct Tree_141452BB0
{
    Node_1410B6680* pRoot;                  // 0x00
    char unk0x08[0x20];

    __forceinline ~Tree_141452BB0() { sub_00000001410B6680(this, pRoot); }
};
struct Flag_141452BB0
{
    bool bSet;
    char unk0x01[0xF];

    __forceinline ~Flag_141452BB0() { bSet = false; }
};
struct MemberA_141452BB0
{
    char data[0x20];

    __forceinline ~MemberA_141452BB0() { sub_0000000141454F50(this); }
};
struct MemberB_141452BB0
{
    char data[0x20];

    __forceinline ~MemberB_141452BB0() { sub_00000001413190D0(this); }
};

struct Object_141452BB0
{
    char unk0x00[0x20];
    Tree_141452BB0 tTree;                   // 0x20
    SharedPtr_141452BB0 tShared;            // 0x48 (its count at 0x50)
    char unk0x58[8];
    Flag_141452BB0 tFlag;                   // 0x60
    MemberA_141452BB0 t70;                  // 0x70
    MemberB_141452BB0 t90;                  // 0x90
};

// makes the compiler emit the deleting destructor (a helper: not compared)
void Delete_141452BB0(Object_141452BB0* pObject)
{
    delete pObject;
}

// 0x0000000141452BB0 thunk vdtor:Object_141452BB0
