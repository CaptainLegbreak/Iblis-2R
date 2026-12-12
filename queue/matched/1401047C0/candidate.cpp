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

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Frees a subtree: recurses into one side, walks down the other
// 0x00000001401047C0
void sub_00000001401047C0(void* pTree, TreeNode* pNode)
{
	while (pNode)
	{
		sub_00000001401047C0(pTree, pNode->pRight);
		TreeNode* pNext = pNode->pLeft;
		sub_0000000140BB4BD0()->Free(pNode);
		pNode = pNext;
	}
}
