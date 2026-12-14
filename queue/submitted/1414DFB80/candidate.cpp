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

struct TreeNode;
struct Tree
{
	TreeNode* pRoot;     // +0x00
};
void sub_00000001401046B0(Tree* pTree);   // 0x00000001401046B0

struct String_1414DFB80
{
	char* pData;                    // 0x00
	unsigned long long nSize;       // 0x08
	long long nCapacity;            // 0x10 (negative while the text is inline)
};

struct Node_1414DFB80
{
	void* pParent;                  // 0x00
	Node_1414DFB80* pRight;         // 0x08
	Node_1414DFB80* pLeft;          // 0x10
	char _unk18[8];                 // 0x18
	String_1414DFB80 tKey;          // 0x20
	char _unk38[0x38];              // 0x38
	Tree tChildren;                 // 0x70
};

// Frees a subtree: each node's child tree and key text, then the node.
// 0x00000001414DFB80
void sub_00000001414DFB80(void* pTree, Node_1414DFB80* pNode)
{
	while (pNode)
	{
		sub_00000001414DFB80(pTree, pNode->pRight);
		Node_1414DFB80* pNext = pNode->pLeft;
		sub_00000001401046B0(&pNode->tChildren);
		if (pNode->tKey.nCapacity >= 0)
		{
			void* pData = pNode->tKey.pData;
			sub_0000000140BB4BD0()->Free(pData);
		}
		sub_0000000140BB4BD0()->Free(pNode);
		pNode = pNext;
	}
}
