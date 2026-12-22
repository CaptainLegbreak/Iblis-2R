struct Unit;

struct Unit_0000000140130B20
{
	char unk0x00[0xA8];
	void* pA8;                  // 0xA8
	char unk0xB0[0x124 - 0xB0];
	unsigned int nFlags124;     // 0x124
	unsigned int nFlags128;     // 0x128
};

struct Light_140097E80;
void sub_0000000140098090(Light_140097E80* pLight);   // 0x0000000140098090
Unit* sub_000000014006EC60(Unit_0000000140130B20* pUnit);   // 0x000000014006EC60
// iblis: differs this caller only knows the flag and pointer fields of the unit
void sub_00000001401300B0(Unit_0000000140130B20* pObject, float fValue);   // 0x00000001401300B0
// iblis: differs this caller only knows the flag and pointer fields of the unit
void sub_0000000140131390(Unit_0000000140130B20* pUnit);   // 0x0000000140131390

// 0x0000000140119820
void sub_0000000140119820(Unit_0000000140130B20* pUnit, float fValue)
{
	if (pUnit && (pUnit->nFlags128 & 0x8000000))
	{
		pUnit->nFlags124 |= 0x10000;
		if (pUnit->pA8)
		{
			sub_0000000140098090((Light_140097E80*)pUnit->pA8);
			pUnit->pA8 = nullptr;
		}
		if (!sub_000000014006EC60(pUnit))
			sub_0000000140131390(pUnit);
		return;
	}
	sub_00000001401300B0(pUnit, fValue);
}
