// A hashed string: keeps the pointer and its 32-bit FNV-1a hash.
struct HashedString_0000000140542630
{
	const char* pString;            // +0x00
	unsigned int nHash;             // +0x08

	HashedString_0000000140542630(const char* szString);
};

// 0x0000000140542630
HashedString_0000000140542630::HashedString_0000000140542630(const char* szString)
{
	unsigned int nHash = 0x811C9DC5;
	pString = szString;
	for (const char* p = szString; *p; ++p)
	{
		nHash = (nHash ^ *p) * 0x1000193;
	}
	this->nHash = nHash;
}
