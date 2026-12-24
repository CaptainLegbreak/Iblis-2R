struct Slot_1412FF2C0
{
	char aData[0x10];

	~Slot_1412FF2C0();   // 0x0000000141298C60
};

struct SlotArray_1412FF2C0
{
	char aStorage[3 * sizeof(Slot_1412FF2C0)];

	~SlotArray_1412FF2C0()
	{
		Slot_1412FF2C0* pSlots = (Slot_1412FF2C0*)aStorage;
		for (int i = 0; i < 3; ++i)
		{
			pSlots[2 - i].~Slot_1412FF2C0();
		}
	}
};

struct Owner_1412FF2C0
{
	char pad00[0x10];
	SlotArray_1412FF2C0 tSlots;   // +0x10

	~Owner_1412FF2C0();
};

// 0x00000001412FF2C0
Owner_1412FF2C0::~Owner_1412FF2C0()
{
}
