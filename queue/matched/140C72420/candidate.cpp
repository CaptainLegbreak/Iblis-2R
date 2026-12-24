class IAllocator_415AEB00
{
public:
	virtual void vfunc0();
	virtual void vfunc1();
	virtual void vfunc2();
	virtual void vfunc3();
	virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Array_140BDC5E0
{
	unsigned char aData[8];
};

void sub_0000000140BDC5E0(Array_140BDC5E0* pArray);   // 0x0000000140BDC5E0

struct TreeNode_140C72420
{
	void* pParent;                   // +0x00
	TreeNode_140C72420* pRight;      // +0x08
	TreeNode_140C72420* pLeft;       // +0x10
	unsigned char pad18[0x58];       // +0x18
	Array_140BDC5E0 tValue;          // +0x70
};

struct Tree_140C72420
{
	TreeNode_140C72420* pRoot;       // +0x00
};

// 0x0000000140C72420
void sub_0000000140C72420(Tree_140C72420* pTree, TreeNode_140C72420* pNode)
{
	while (pNode)
	{
		sub_0000000140C72420(pTree, pNode->pRight);
		TreeNode_140C72420* pNext = pNode->pLeft;
		sub_0000000140BDC5E0(&pNode->tValue);
		sub_0000000140B3AC60()->Free(pNode);
		pNode = pNext;
	}
}
