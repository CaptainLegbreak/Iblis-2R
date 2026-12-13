// Looks an entry up by name in a null-terminated, read-only table of entry pointers; returns null when no entry's
// name matches.
struct Entry_140B87890
{
	const char* pName;      // +0x00
};

extern Entry_140B87890* const g_00000001416A80A8[];   // 0x00000001416A80A8
int sub_0000000140BA0270(const char* pName, const char* pOther);   // 0x0000000140BA0270

// 0x0000000140B87890
Entry_140B87890* sub_0000000140B87890(const char* pName)
{
	Entry_140B87890* const* ppEntry = g_00000001416A80A8;
	for (Entry_140B87890* pEntry = *ppEntry; pEntry; pEntry = *++ppEntry)
	{
		if (sub_0000000140BA0270(pEntry->pName, pName))
			return pEntry;
	}
	return nullptr;
}
