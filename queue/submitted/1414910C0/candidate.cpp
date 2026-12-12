extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);

struct Buffer_1414910C0
{
	void* p00;
	void* p08;
	unsigned long long nUsed;   // +0x10
	char* pBegin;               // +0x18
	char* pEnd;                 // +0x20
	void* p28;
	unsigned long long nPos;    // +0x30

	void Clear();
};

// 0x00000001414910C0
void Buffer_1414910C0::Clear()
{
	unsigned long long nSize = pEnd - pBegin;
	if (nSize)
	{
		memset(pBegin, 0, nSize);
	}
	nPos = 0;
	nUsed = 0;
}
