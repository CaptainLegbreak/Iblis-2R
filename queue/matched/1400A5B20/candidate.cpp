class IAllocator_415AEB00
{
public:
	virtual void vfunc0();
	virtual void vfunc1();
	virtual void vfunc2();
	virtual void vfunc3();
	virtual void Free(void* pMemory);
};

struct TreeNode
{
	void* pParent;       // +0x00
	TreeNode* pRight;    // +0x08
	TreeNode* pLeft;     // +0x10
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Frees a subtree: recurses into one side, walks down the other
// 0x00000001400A5B20
void sub_00000001400A5B20(void* pTree, TreeNode* pNode)
{
	while (pNode)
	{
		sub_00000001400A5B20(pTree, pNode->pRight);
		TreeNode* pNext = pNode->pLeft;
		sub_0000000140B3AC60()->Free(pNode);
		pNode = pNext;
	}
}
