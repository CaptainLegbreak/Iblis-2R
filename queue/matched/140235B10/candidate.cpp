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

struct Entry_140235B10
{
	char* pText;                    // 0x00
	unsigned long long nLength;     // 0x08
	long long nCapacity;            // 0x10 (negative while the text is inline)
	char _unk18[0x20];              // 0x18

	~Entry_140235B10()
	{
		if (nCapacity >= 0)
		{
			void* p = pText;
			sub_0000000140BB4BD0()->Free(p);
		}
	}
};

struct Array_140235B10
{
	Entry_140235B10* pData;         // 0x00
	unsigned long long nCount;      // 0x08
	long long nCapacity;            // 0x10 (negative while the storage is not owned)
};

// Destroys every entry, then frees the storage it owns.
// 0x0000000140235B10
void sub_0000000140235B10(Array_140235B10* pArray)
{
	Entry_140235B10* pEntry = pArray->pData;
	Entry_140235B10* pEnd = pEntry + pArray->nCount;
	for (; pEntry != pEnd; ++pEntry)
		pEntry->~Entry_140235B10();
	if (pArray->nCapacity >= 0)
	{
		void* p = pArray->pData;
		sub_0000000140BB4BD0()->Free(p);
		pArray->pData = 0;
	}
}
