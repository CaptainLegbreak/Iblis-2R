struct Text_140583190
{
	void* pFirst;                    // +0x00
	void* pSecond;                   // +0x08
	char* pString;                   // +0x10
	unsigned long long nLength;      // +0x18
	unsigned long long nCapacity;    // +0x20, top bit set while pString is the local buffer
	char szBuffer[0xA0];             // +0x28
	void* pThird;                    // +0xC8
	void* pFourth;                   // +0xD0

	Text_140583190();
};

// 0x0000000140583190
Text_140583190::Text_140583190()
{
	pString = szBuffer;
	pFirst = nullptr;
	pSecond = nullptr;
	nLength = 0;
	*pString = '\0';
	nCapacity = 0x800000000000009AULL;
	pThird = nullptr;
	pFourth = nullptr;
}
