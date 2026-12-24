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
void sub_00000001400E8110(void* pTree, TreeNode* pNode);   // 0x00000001400E8110

struct Tree
{
	TreeNode* pRoot;     // +0x00

	__forceinline ~Tree() noexcept
	{
		TreeNode* pNode = pRoot;
		while (pNode)
		{
			sub_00000001400E8110(this, pNode->pRight);
			TreeNode* pNext = pNode->pLeft;
			sub_0000000140B3AC60()->Free(pNode);
			pNode = pNext;
		}
	}
};

struct OwnedArray_14050EB30
{
	void* pData;                    // 0x00
	unsigned long long nCount;      // 0x08
	long long nCapacity;            // 0x10
	__forceinline ~OwnedArray_14050EB30() noexcept
	{
		if (nCapacity >= 0)
		{
			void* pOld = pData;
			sub_0000000140B3AC60()->Free(pOld);
			pData = nullptr;
		}
	}
};

struct Object_14050EB30
{
	char _unk0x00[0x10];
	Tree tTree;                     // 0x10
	char _unk0x18[0x20];
	OwnedArray_14050EB30 tArray;    // 0x38

	~Object_14050EB30();
};

// Frees the array, then every node of the tree.
// 0x000000014050EB30
Object_14050EB30::~Object_14050EB30()
{
}
