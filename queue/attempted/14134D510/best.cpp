// Restores the red-black properties of a tree after pNode was inserted red: recolours while the parent and the
// uncle are red, otherwise rotates around the grandparent; the root ends black.
struct RBNode_1400BD060
{
    RBNode_1400BD060* pParent;      // 0x00
    RBNode_1400BD060* pLeft;        // 0x08
    RBNode_1400BD060* pRight;       // 0x10
    bool bBlack;                    // 0x18
};

static inline void RotateLeft_1400BD060(RBNode_1400BD060** ppRoot, RBNode_1400BD060* pNode)
{
    RBNode_1400BD060* pChild = pNode->pRight;
    pNode->pRight = pChild->pLeft;
    if (pChild->pLeft)
        pChild->pLeft->pParent = pNode;
    pChild->pParent = pNode->pParent;
    if (pNode == *ppRoot)
        *ppRoot = pChild;
    else if (pNode == pNode->pParent->pLeft)
        pNode->pParent->pLeft = pChild;
    else
        pNode->pParent->pRight = pChild;
    pChild->pLeft = pNode;
    pNode->pParent = pChild;
}

static inline void RotateRight_1400BD060(RBNode_1400BD060** ppRoot, RBNode_1400BD060* pNode)
{
    RBNode_1400BD060* pChild = pNode->pLeft;
    pNode->pLeft = pChild->pRight;
    if (pChild->pRight)
        pChild->pRight->pParent = pNode;
    pChild->pParent = pNode->pParent;
    if (pNode == *ppRoot)
        *ppRoot = pChild;
    else if (pNode == pNode->pParent->pRight)
        pNode->pParent->pRight = pChild;
    else
        pNode->pParent->pLeft = pChild;
    pChild->pRight = pNode;
    pNode->pParent = pChild;
}

__declspec(noinline)
// 0x00000001400BD060
static void sub_00000001400BD060(RBNode_1400BD060** ppRoot, RBNode_1400BD060* pNode)
{
    while (pNode != *ppRoot && !pNode->pParent->bBlack)
    {
        RBNode_1400BD060* pGrand = pNode->pParent->pParent;
        if (pNode->pParent == pGrand->pLeft)
        {
            RBNode_1400BD060* pUncle = pGrand->pRight;
            if (pUncle && !pUncle->bBlack)
            {
                pNode->pParent->bBlack = true;
                pUncle->bBlack = true;
                pGrand->bBlack = false;
                pNode = pGrand;
            }
            else
            {
                if (pNode == pNode->pParent->pRight)
                {
                    pNode = pNode->pParent;
                    RotateLeft_1400BD060(ppRoot, pNode);
                }
                pNode->pParent->bBlack = true;
                pGrand->bBlack = false;
                RotateRight_1400BD060(ppRoot, pGrand);
            }
        }
        else
        {
            RBNode_1400BD060* pUncle = pGrand->pLeft;
            if (pUncle && !pUncle->bBlack)
            {
                pNode->pParent->bBlack = true;
                pUncle->bBlack = true;
                pGrand->bBlack = false;
                pNode = pGrand;
            }
            else
            {
                if (pNode == pNode->pParent->pLeft)
                {
                    pNode = pNode->pParent;
                    RotateRight_1400BD060(ppRoot, pNode);
                }
                pNode->pParent->bBlack = true;
                pGrand->bBlack = false;
                RotateLeft_1400BD060(ppRoot, pGrand);
            }
        }
    }
    (*ppRoot)->bBlack = true;
}
// Steps a tree iterator back to the previous node.
__declspec(noinline)
// 0x00000001400B0EC0
static RBNode_1400BD060* sub_00000001400B0EC0(RBNode_1400BD060* pNode)
{
    RBNode_1400BD060* pResult;
    if (!pNode->bBlack && pNode->pParent->pParent == pNode)
    {
        pResult = pNode->pRight;
    }
    else if (pNode->pLeft)
    {
        pResult = pNode->pLeft;
        while (pResult->pRight)
            pResult = pResult->pRight;
    }
    else
    {
        while (pNode == (pResult = pNode->pParent)->pLeft)
            pNode = pResult;
    }
    return pResult;
}

#include <new>
using Size=unsigned long long;
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Allocator_134D510;struct VTable_134D510{void(*slot0)();void*(*allocate)(Allocator_134D510*,Size,Size);};struct Allocator_134D510{VTable_134D510*table;};
struct Value_134D510{Size first,second;Value_134D510(){first=0;second=0;}};
struct Node_134D510:RBNode_1400BD060{Size key;Value_134D510 value;Node_134D510(Size k):key(k){}};
struct Tree_134D510:RBNode_1400BD060{Size count;};
static inline Size Key_134D510(RBNode_1400BD060*p){return static_cast<Node_134D510*>(p)->key;}
// non-original observed tree/header/node value view. The sentinel is the real common base; only actual nodes carry key/value fields. Complete verified predecessor/rebalance bodies expose real clobbers, not guessed register contracts.
static __forceinline Node_134D510*Insert_134D510(Tree_134D510*self,const Size*key){
 auto node=self->pParent;RBNode_1400BD060*parent=self;RBNode_1400BD060**slot;RBNode_1400BD060*result;Size lastKey;
 if(node){Size wanted=*key;do{parent=node;lastKey=Key_134D510(node);if(wanted<lastKey)node=node->pLeft;else node=node->pRight;}while(node);
 if(wanted>=lastKey){result=parent;if(wanted<=lastKey)goto done;slot=&parent->pRight;goto insert;}}
 if(parent!=self->pLeft){auto prev=sub_00000001400B0EC0(parent);if(Key_134D510(prev)>=*key){result=prev;goto done;}}
 slot=&parent->pLeft;
 insert:
 result=parent;
 if(slot){
 auto a=reinterpret_cast<Allocator_134D510*>(sub_0000000140BB4BD0());auto allocate=a->table->allocate;auto created=new(allocate(a,sizeof(Node_134D510),16))Node_134D510(*key);
 ++self->count;created->pParent=parent;created->pLeft=nullptr;created->pRight=nullptr;created->bBlack=false;
 if(parent==self){self->pParent=created;self->pLeft=created;self->pRight=created;}
 else{*slot=created;if(parent==self->pLeft && slot==&parent->pLeft)self->pLeft=created;if(parent==self->pRight && slot==&parent->pRight)self->pRight=created;}
 sub_00000001400BD060(&self->pParent,created);result=created;
 }
 done:return static_cast<Node_134D510*>(result);

}

// 0x000000014134D510
Value_134D510*sub_000000014134D510(Tree_134D510*self,const Size*key){auto bytes=reinterpret_cast<unsigned char*>(Insert_134D510(self,key));bytes+=0x28;return reinterpret_cast<Value_134D510*>(bytes);}


// non-original byte-address accessor forms the actual mapped-value subobject at node+0x28 within its observed56-byte allocation; it adds no read or field.
