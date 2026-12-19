struct IAllocator_415AEB00;
struct AllocatorVtbl_1405D16A0{void* slot0;void*(*Allocate)(IAllocator_415AEB00*,unsigned __int64,unsigned __int64);};
struct IAllocator_415AEB00{AllocatorVtbl_1405D16A0* pVtbl;};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Payload_1405D16A0{void* first;unsigned __int64 second;};
struct TreeNode_1414EDB70{TreeNode_1414EDB70* pParent;TreeNode_1414EDB70* pLeft;TreeNode_1414EDB70* pRight;unsigned char nColor;Payload_1405D16A0 payload;};
struct Tree_14057F7B0;
// non-original: inferred binary-tree clone with parent0/children8,10/color18; known MSSTL/EASTL layouts differ, vendor identity unproved.
// 0x00000001405D16A0
TreeNode_1414EDB70* sub_00000001405D16A0(Tree_14057F7B0* tree,TreeNode_1414EDB70* source,Tree_14057F7B0* parent){
 if(!source)return nullptr;
 auto allocator=sub_0000000140BB4BD0();auto allocate=allocator->pVtbl->Allocate;
 auto copy=(TreeNode_1414EDB70*)allocate(allocator,sizeof(TreeNode_1414EDB70),16);
 copy->payload=source->payload;copy->pParent=(TreeNode_1414EDB70*)parent;
 copy->pLeft=sub_00000001405D16A0(tree,source->pLeft,(Tree_14057F7B0*)copy);
 copy->pRight=sub_00000001405D16A0(tree,source->pRight,(Tree_14057F7B0*)copy);
 copy->nColor=source->nColor;return copy;
}

