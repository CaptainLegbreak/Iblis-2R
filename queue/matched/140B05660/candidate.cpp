struct Object_140B05560
{
	char pad00[0x38];
	void* pOwner;   // +0x38
};

void sub_0000000140B05560(Object_140B05560* pThis);   // 0x0000000140B05560

struct Owner_140B05660
{
	char pad00[0x08];
	Object_140B05560* pChild;   // +0x08
};

// 0x0000000140B05660
void sub_0000000140B05660(Owner_140B05660* pOwner)
{
	if (!pOwner)
		return;
	if (pOwner->pChild)
	{
		pOwner->pChild->pOwner = nullptr;
		sub_0000000140B05560(pOwner->pChild);
		pOwner->pChild = nullptr;
	}
}
