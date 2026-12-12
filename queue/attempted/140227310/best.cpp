struct Entry_140227310
{
	int nType;   // +0x00
	int nId;     // +0x04
};

struct Owner_140227310
{
	char pad000[0x608];
	Entry_140227310* pEntry;   // +0x608
};

Entry_140227310* sub_000000014015F340(Owner_140227310* pOwner);   // 0x000000014015F340

// 0x0000000140227310
bool sub_0000000140227310(Owner_140227310* pOwner)
{
	Entry_140227310* pCurrent = sub_000000014015F340(pOwner);
	if (!pCurrent)
		return true;
	Entry_140227310* pEntry = pOwner->pEntry;
	if (!pEntry)
		return false;
	if (pEntry->nId != pCurrent->nId)
		return false;
	return true;
}
