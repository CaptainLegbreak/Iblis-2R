// Looks an entry up by name in a null-terminated, read-only table of entry pointers; returns null when no entry's
// name matches.
struct Entry_140B0D920
{
	const char* pName;      // +0x00
};

extern Entry_140B0D920* const g_00000001415C2138[];   // 0x00000001415C2138
int sub_0000000140B26300(const char* pName, const char* pOther);   // 0x0000000140B26300

// 0x0000000140B0D920
Entry_140B0D920* sub_0000000140B0D920(const char* pName)
{
	Entry_140B0D920* const* ppEntry = g_00000001415C2138;
	for (Entry_140B0D920* pEntry = *ppEntry; pEntry; pEntry = *++ppEntry)
	{
		if (sub_0000000140B26300(pEntry->pName, pName))
			return pEntry;
	}
	return nullptr;
}
