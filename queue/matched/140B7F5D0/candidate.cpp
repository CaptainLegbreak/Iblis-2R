struct Object_140B7F4D0
{
	char pad00[0x38];
	void* pOwner;   // +0x38
};

void sub_0000000140B7F4D0(Object_140B7F4D0* pThis);   // 0x0000000140B7F4D0

struct Owner_140B7F5D0
{
	char pad00[0x08];
	Object_140B7F4D0* pChild;   // +0x08
};

// 0x0000000140B7F5D0
void sub_0000000140B7F5D0(Owner_140B7F5D0* pOwner)
{
	if (!pOwner)
		return;
	if (pOwner->pChild)
	{
		pOwner->pChild->pOwner = nullptr;
		sub_0000000140B7F4D0(pOwner->pChild);
		pOwner->pChild = nullptr;
	}
}
