struct Slot_14138E1C0
{
	char aData[0x10];

	~Slot_14138E1C0();   // 0x000000014131F210
};

struct SlotArray_14138E1C0
{
	char aStorage[3 * sizeof(Slot_14138E1C0)];

	~SlotArray_14138E1C0()
	{
		Slot_14138E1C0* pSlots = (Slot_14138E1C0*)aStorage;
		for (int i = 0; i < 3; ++i)
		{
			pSlots[2 - i].~Slot_14138E1C0();
		}
	}
};

struct Owner_14138E1C0
{
	char pad00[0x10];
	SlotArray_14138E1C0 tSlots;   // +0x10

	~Owner_14138E1C0();
};

// 0x000000014138E1C0
Owner_14138E1C0::~Owner_14138E1C0()
{
}
