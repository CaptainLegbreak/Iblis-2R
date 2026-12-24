struct IAllocator_415AEB00;
struct AllocatorVtbl_140562AF0{void* slot0;void*(*Allocate)(IAllocator_415AEB00*,unsigned __int64,unsigned __int64);};
struct IAllocator_415AEB00{AllocatorVtbl_140562AF0* pVtbl;};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Payload_140562AF0{void* first;unsigned __int64 second;};
struct TreeNode_14145F540{TreeNode_14145F540* pParent;TreeNode_14145F540* pLeft;TreeNode_14145F540* pRight;unsigned char nColor;Payload_140562AF0 payload;};
struct Tree_140510DA0;
// non-original: inferred binary-tree clone with parent0/children8,10/color18; known MSSTL/EASTL layouts differ, vendor identity unproved.
// 0x0000000140562AF0
TreeNode_14145F540* sub_0000000140562AF0(Tree_140510DA0* tree,TreeNode_14145F540* source,Tree_140510DA0* parent){
 if(!source)return nullptr;
 auto allocator=sub_0000000140B3AC60();auto allocate=allocator->pVtbl->Allocate;
 auto copy=(TreeNode_14145F540*)allocate(allocator,sizeof(TreeNode_14145F540),16);
 copy->payload=source->payload;copy->pParent=(TreeNode_14145F540*)parent;
 copy->pLeft=sub_0000000140562AF0(tree,source->pLeft,(Tree_140510DA0*)copy);
 copy->pRight=sub_0000000140562AF0(tree,source->pRight,(Tree_140510DA0*)copy);
 copy->nColor=source->nColor;return copy;
}

