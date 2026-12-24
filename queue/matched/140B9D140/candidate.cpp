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

struct sub_0000000140B9D4C0_Object
{
	unsigned char aData[8];
};

void sub_0000000140B9D4C0(sub_0000000140B9D4C0_Object* pThis);   // 0x0000000140B9D4C0

struct TreeNode_140B9D290
{
	void* pParent;                   // +0x00
	TreeNode_140B9D290* pRight;      // +0x08
	TreeNode_140B9D290* pLeft;       // +0x10
	unsigned char pad18[0x10];       // +0x18
	sub_0000000140B9D4C0_Object tValue;          // +0x28
};

struct Tree_140B9D290
{
	TreeNode_140B9D290* pRoot;       // +0x00
};

void sub_0000000140B9D290(Tree_140B9D290* pTree, TreeNode_140B9D290* pNode);   // 0x0000000140B9D290

// 0x0000000140B9D140
void sub_0000000140B9D140(Tree_140B9D290* pTree)
{
	TreeNode_140B9D290* pNode = pTree->pRoot;
	while (pNode)
	{
		sub_0000000140B9D290(pTree, pNode->pRight);
		TreeNode_140B9D290* pNext = pNode->pLeft;
		sub_0000000140B9D4C0(&pNode->tValue);
		sub_0000000140B3AC60()->Free(pNode);
		pNode = pNext;
	}
}
