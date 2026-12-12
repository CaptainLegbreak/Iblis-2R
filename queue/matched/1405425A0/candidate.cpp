// A hashed string: keeps the pointer and its 32-bit FNV-1a hash.
struct HashedString_00000001405425A0
{
	const char* pString;            // +0x00
	unsigned int nHash;             // +0x08

	HashedString_00000001405425A0(const char* szString);
};

// 0x00000001405425A0
HashedString_00000001405425A0::HashedString_00000001405425A0(const char* szString)
{
	unsigned int nValue = 0x811C9DC5;
	char c = *szString;
	pString = szString;
	while (c)
	{
		nValue = (nValue ^ c) * 0x1000193;
		c = *++szString;
	}
	nHash = nValue;
}
