#include "D2R/Allocator.h"
struct TreeNode_140CF2D80; struct Tree_140CF2D80;

void sub_0000000140CF2D80(Tree_140CF2D80* pTree, TreeNode_140CF2D80* pNode);   // 0x0000000140CF2D80

// Scalar deleting destructor (compiler-made in the original): frees the children at +0x48, then the object when
// asked to. The object stays a plain pointer here: written as a struct access, the compiler drops the null check
// before the free that the original keeps.
// 0x0000000140D1F150
void* sub_0000000140D1F150(void* pObject, unsigned int nFlags)
{
    void** ppChildren = reinterpret_cast<void**>(static_cast<char*>(pObject) + 0x48);
    sub_0000000140CF2D80(reinterpret_cast<Tree_140CF2D80*>(ppChildren), reinterpret_cast<TreeNode_140CF2D80*>(*ppChildren));
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
