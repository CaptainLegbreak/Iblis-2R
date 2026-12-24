struct State_1409807D0
{
	unsigned long long a[5];
};

struct Target_1409807D0
{
	char pad00[0x98];
	State_1409807D0 tState;   // +0x98
};

struct Update_1409807D0
{
	char pad00[0x10];
	Target_1409807D0* pTarget;    // +0x10
	char pad18[0x8];
	State_1409807D0* pState;      // +0x20

	void Apply();
};

// 0x00000001409807D0
void Update_1409807D0::Apply()
{
	if (pTarget)
	{
		pTarget->tState = *pState;
	}
}
