class IAllocator_415AEB00
{
public:
	virtual void vfunc0();
	virtual void vfunc1();
	virtual void vfunc2();
	virtual void vfunc3();
	virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Value_140C17E10
{
	unsigned char aData[8];
};

void sub_0000000140C18190(Value_140C17E10* pValue);   // 0x0000000140C18190

struct TreeNode_140C17E10
{
	void* pParent;                   // +0x00
	TreeNode_140C17E10* pRight;      // +0x08
	TreeNode_140C17E10* pLeft;       // +0x10
	unsigned char pad18[0x10];       // +0x18
	Value_140C17E10 tValue;          // +0x28
};

struct Tree_140C17E10
{
	TreeNode_140C17E10* pRoot;       // +0x00
};

void sub_0000000140C17F60(Tree_140C17E10* pTree, TreeNode_140C17E10* pNode);   // 0x0000000140C17F60

// 0x0000000140C17E10
void sub_0000000140C17E10(Tree_140C17E10* pTree)
{
	TreeNode_140C17E10* pNode = pTree->pRoot;
	while (pNode)
	{
		sub_0000000140C17F60(pTree, pNode->pRight);
		TreeNode_140C17E10* pNext = pNode->pLeft;
		sub_0000000140C18190(&pNode->tValue);
		sub_0000000140BB4BD0()->Free(pNode);
		pNode = pNext;
	}
}
