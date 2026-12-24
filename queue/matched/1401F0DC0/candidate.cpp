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

struct Entry_1401F0DC0
{
	char* pText;                    // 0x00
	unsigned long long nLength;     // 0x08
	long long nCapacity;            // 0x10 (negative while the text is inline)
	char _unk18[0x20];              // 0x18

	~Entry_1401F0DC0()
	{
		if (nCapacity >= 0)
		{
			void* p = pText;
			sub_0000000140B3AC60()->Free(p);
		}
	}
};

struct Array_1401F0DC0
{
	Entry_1401F0DC0* pData;         // 0x00
	unsigned long long nCount;      // 0x08
	long long nCapacity;            // 0x10 (negative while the storage is not owned)
};

// Destroys every entry, then frees the storage it owns.
// 0x00000001401F0DC0
void sub_00000001401F0DC0(Array_1401F0DC0* pArray)
{
	Entry_1401F0DC0* pEntry = pArray->pData;
	Entry_1401F0DC0* pEnd = pEntry + pArray->nCount;
	for (; pEntry != pEnd; ++pEntry)
		pEntry->~Entry_1401F0DC0();
	if (pArray->nCapacity >= 0)
	{
		void* p = pArray->pData;
		sub_0000000140B3AC60()->Free(p);
		pArray->pData = 0;
	}
}
