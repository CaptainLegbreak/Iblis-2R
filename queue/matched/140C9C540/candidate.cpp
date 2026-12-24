#include "D2R/Allocator.h"
struct TreeNode_140C72420; struct Tree_140C72420;

void sub_0000000140C72420(Tree_140C72420* pTree, TreeNode_140C72420* pNode);   // 0x0000000140C72420

// Scalar deleting destructor (compiler-made in the original): frees the children at +0x48, then the object when
// asked to. The object stays a plain pointer here: written as a struct access, the compiler drops the null check
// before the free that the original keeps.
// 0x0000000140C9C540
void* sub_0000000140C9C540(void* pObject, unsigned int nFlags)
{
    void** ppChildren = reinterpret_cast<void**>(static_cast<char*>(pObject) + 0x48);
    sub_0000000140C72420(reinterpret_cast<Tree_140C72420*>(ppChildren), reinterpret_cast<TreeNode_140C72420*>(*ppChildren));
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
