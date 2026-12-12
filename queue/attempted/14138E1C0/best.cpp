struct Slot_14138E1C0
{
	char aData[0x10];

	~Slot_14138E1C0();   // 0x000000014131F210
};

struct SlotSet_14138E1C0
{
	Slot_14138E1C0 tFirst;    // +0x00
	Slot_14138E1C0 tSecond;   // +0x10
	Slot_14138E1C0 tThird;    // +0x20
};

struct Owner_14138E1C0
{
	char pad00[0x10];
	SlotSet_14138E1C0 tSlots;   // +0x10

	~Owner_14138E1C0();
};

// 0x000000014138E1C0
Owner_14138E1C0::~Owner_14138E1C0()
{
}
