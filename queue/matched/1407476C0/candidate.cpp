struct State_1407476C0
{
	char pad00[0x02];
	bool bFlag2;     // +0x02
	char pad03;
	bool bFlag4;     // +0x04
	char pad05;
	bool bFlag6;     // +0x06
	char pad07;
	bool bFlag8;     // +0x08
	char pad09;
	bool bFlagA;     // +0x0A
	char pad0B;
	bool bFlagC;     // +0x0C
	char pad0D[0x93];
	void* pData;     // +0xA0

	void sub_0000000140748830(void* pData);   // 0x0000000140748830
	void Reset();
};

// 0x00000001407476C0
void State_1407476C0::Reset()
{
	if (pData)
		sub_0000000140748830(pData);
	bFlagC = false;
	bFlagA = false;
	bFlag8 = false;
	bFlag6 = false;
	bFlag4 = false;
	bFlag2 = false;
}
