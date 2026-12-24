#pragma pack(push, 4)
struct Entry_1405A1630
{
	char pad00[0x0C];
	void* pKey;   // +0x0C
};
#pragma pack(pop)

struct Owner_1405A1630
{
	char pad00[0x18];
	void* pKey;   // +0x18
};

void StopEntry(Entry_1405A1630* pEntry);   // 0x00000001400EE210

extern Entry_1405A1630** g_0000000141D23060;   // 0x0000000141D23060
extern unsigned long long g_0000000141D23068;  // 0x0000000141D23068

// 0x00000001405A1630
void sub_00000001405A1630(Owner_1405A1630* pOwner)
{
	void* pKey = pOwner->pKey;
	if (!pKey)
		return;
	Entry_1405A1630** pEnd = g_0000000141D23060 + g_0000000141D23068;
	for (Entry_1405A1630** pEntry = g_0000000141D23060; pEntry != pEnd; ++pEntry)
	{
		if ((*pEntry)->pKey == pKey)
		{
			StopEntry(*pEntry);
			return;
		}
	}
}
