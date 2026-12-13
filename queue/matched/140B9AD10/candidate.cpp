struct Unit_0000000140B9AD10
{
	char aPad[0x3A9];
	char bFlag;                     // +0x3A9
};

struct Owner_0000000140B9AD10
{
	char aPad[0x18];
	Unit_0000000140B9AD10* pUnit;   // +0x18
};

int sub_0000000140B8B790(Owner_0000000140B9AD10* pOwner, Unit_0000000140B9AD10* pUnit, void* pThird, void* pSecond);   // 0x0000000140B8B790

// 0x0000000140B9AD10
void sub_0000000140B9AD10(Owner_0000000140B9AD10* pOwner, void* pSecond, void* pThird)
{
	Unit_0000000140B9AD10* pUnit = pOwner->pUnit;
	if (sub_0000000140B8B790(pOwner, pUnit, pThird, pSecond) && pUnit->bFlag != 1)
	{
		pUnit->bFlag = 1;
	}
}
