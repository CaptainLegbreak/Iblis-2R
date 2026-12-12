#pragma pack(push, 4)
struct Entry_140610610
{
	char pad00[0x0C];
	void* pKey;   // +0x0C
};
#pragma pack(pop)

struct Owner_140610610
{
	char pad00[0x18];
	void* pKey;   // +0x18
};

void sub_000000014010D5D0(Entry_140610610* pEntry);   // 0x000000014010D5D0

extern Entry_140610610** g_0000000141E122A0;   // 0x0000000141E122A0
extern unsigned long long g_0000000141E122A8;  // 0x0000000141E122A8

// 0x0000000140610610
void sub_0000000140610610(Owner_140610610* pOwner)
{
	void* pKey = pOwner->pKey;
	if (!pKey)
		return;
	Entry_140610610** pEnd = g_0000000141E122A0 + g_0000000141E122A8;
	for (Entry_140610610** pEntry = g_0000000141E122A0; pEntry != pEnd; ++pEntry)
	{
		if ((*pEntry)->pKey == pKey)
		{
			sub_000000014010D5D0(*pEntry);
			return;
		}
	}
}
