struct Target_140AF3C00;

void sub_0000000140ADE590(Target_140AF3C00* pTarget, int nValue);   // 0x0000000140ADE590

struct Owner_140AF3C00
{
	char pad000[0x148];
	Target_140AF3C00* pTarget;   // +0x148
	char pad150[0x20];
	int nState;                  // +0x170
	bool bReset;                 // +0x174

	void sub_0000000140AF5200();   // 0x0000000140AF5200
	int Reset();
};

// 0x0000000140AF3C00
int Owner_140AF3C00::Reset()
{
	sub_0000000140AF5200();
	nState = 0;
	bReset = true;
	sub_0000000140ADE590(pTarget, 0);
	return 0;
}
