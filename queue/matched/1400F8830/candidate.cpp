struct Unit;

struct Unit_1400EE480
{
	char unk0x00[0xA8];
	void* pA8;                  // 0xA8
	char unk0xB0[0x124 - 0xB0];
	unsigned int nFlags124;     // 0x124
	unsigned int nFlags128;     // 0x128
};

struct Light_140087830;
void sub_0000000140087A40(Light_140087830* pLight);   // 0x0000000140087A40
Unit* sub_0000000140067500(Unit_1400EE480* pUnit);   // 0x0000000140067500
// iblis: differs this caller only knows the flag and pointer fields of the unit
void sub_000000014010EBA0(Unit_1400EE480* pObject, float fValue);   // 0x000000014010EBA0
// iblis: differs this caller only knows the flag and pointer fields of the unit
void sub_000000014010FEA0(Unit_1400EE480* pUnit);   // 0x000000014010FEA0

// 0x00000001400F8830
void sub_00000001400F8830(Unit_1400EE480* pUnit, float fValue)
{
	if (pUnit && (pUnit->nFlags128 & 0x8000000))
	{
		pUnit->nFlags124 |= 0x10000;
		if (pUnit->pA8)
		{
			sub_0000000140087A40((Light_140087830*)pUnit->pA8);
			pUnit->pA8 = nullptr;
		}
		if (!sub_0000000140067500(pUnit))
			sub_000000014010FEA0(pUnit);
		return;
	}
	sub_000000014010EBA0(pUnit, fValue);
}
