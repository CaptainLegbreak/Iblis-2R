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
void sub_00000001401047C0(void* pTree, TreeNode* pNode);   // 0x00000001401047C0

struct Tree_14057F7B0
{
	TreeNode* pRoot;     // +0x00
	void* pFirst;        // +0x08, the tree itself when empty
	void* pLast;         // +0x10, the tree itself when empty
	void* p18;           // +0x18
	unsigned long long nSize;   // +0x20
};

// Frees every node of the tree and resets it to empty.
// 0x000000014057F7B0
void sub_000000014057F7B0(Tree_14057F7B0* pTree)
{
	TreeNode* pNode = pTree->pRoot;
	while (pNode)
	{
		sub_00000001401047C0(pTree, pNode->pRight);
		TreeNode* pNext = pNode->pLeft;
		sub_0000000140BB4BD0()->Free(pNode);
		pNode = pNext;
	}
	pTree->pFirst = pTree;
	pTree->pRoot = 0;
	pTree->nSize = 0;
	pTree->pLast = pTree;
}
