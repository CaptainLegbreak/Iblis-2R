struct Target_140A79E70;

void sub_0000000140A64800(Target_140A79E70* pTarget, int nValue);   // 0x0000000140A64800

struct Owner_140A79E70
{
	char pad000[0x148];
	Target_140A79E70* pTarget;   // +0x148
	char pad150[0x20];
	int nState;                  // +0x170
	bool bReset;                 // +0x174

	void sub_0000000140A7B470();   // 0x0000000140A7B470
	int Reset();
};

// 0x0000000140A79E70
int Owner_140A79E70::Reset()
{
	sub_0000000140A7B470();
	nState = 0;
	bReset = true;
	sub_0000000140A64800(pTarget, 0);
	return 0;
}
