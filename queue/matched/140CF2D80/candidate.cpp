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

struct Array_140CF2DF0
{
	unsigned char aData[8];
};

void sub_0000000140CF2DF0(Array_140CF2DF0* pArray);   // 0x0000000140CF2DF0

struct TreeNode_140CF2D80
{
	void* pParent;                   // +0x00
	TreeNode_140CF2D80* pRight;      // +0x08
	TreeNode_140CF2D80* pLeft;       // +0x10
	unsigned char pad18[0x58];       // +0x18
	Array_140CF2DF0 tValue;          // +0x70
};

struct Tree_140CF2D80
{
	TreeNode_140CF2D80* pRoot;       // +0x00
};

// 0x0000000140CF2D80
void sub_0000000140CF2D80(Tree_140CF2D80* pTree, TreeNode_140CF2D80* pNode)
{
	while (pNode)
	{
		sub_0000000140CF2D80(pTree, pNode->pRight);
		TreeNode_140CF2D80* pNext = pNode->pLeft;
		sub_0000000140CF2DF0(&pNode->tValue);
		sub_0000000140BB4BD0()->Free(pNode);
		pNode = pNext;
	}
}
