struct alignas(16) Quad_1407880E0
{
	float a[4];
};

extern const Quad_1407880E0 g_000000014165A0A0;   // 0x000000014165A0A0

struct State_1407880E0
{
	Quad_1407880E0 tValue;   // +0x00
	void* aSlots[7];         // +0x10
	bool bActive;            // +0x48
	int nIndex;              // +0x4C

	void Reset();
};

// 0x00000001407880E0
void State_1407880E0::Reset()
{
	tValue = g_000000014165A0A0;
	for (int i = 0; i < 7; ++i)
	{
		aSlots[i] = nullptr;
	}
	bActive = false;
	nIndex = -1;
}
