struct alignas(16) Quad_14071CD40
{
	float a[4];
};

extern const Quad_14071CD40 g_0000000141578370;   // 0x0000000141578370

struct State_14071CD40
{
	Quad_14071CD40 tValue;   // +0x00
	void* aSlots[7];         // +0x10
	bool bActive;            // +0x48
	int nIndex;              // +0x4C

	void Reset();
};

// 0x000000014071CD40
void State_14071CD40::Reset()
{
	tValue = g_0000000141578370;
	for (int i = 0; i < 7; ++i)
	{
		aSlots[i] = nullptr;
	}
	bActive = false;
	nIndex = -1;
}
