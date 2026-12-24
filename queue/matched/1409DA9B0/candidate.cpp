struct Base_1409DA9B0
{
	virtual void Slot0();
	char pad08[0x18];
};

struct Listener_1409DA9B0
{
	virtual void Handle(int nA, int nB, int nC, int nD, void* pE) = 0;
};

class Recorder_1409DA9B0 : public Base_1409DA9B0, public Listener_1409DA9B0
{
public:
	void Handle(int nA, int nB, int nC, int nD, void* pE) override;

	char pad28[0x68];
	void* pTarget;   // +0x90
};

struct sub_00000001409E4DA0_Object;
struct sub_00000001409E4DA0_Table;
struct sub_00000001409E4DA0_Item;
void sub_00000001409E4DA0(sub_00000001409E4DA0_Object* pObject, const sub_00000001409E4DA0_Table* pTable, unsigned int nIndex, unsigned int nSlot, int nOffset, unsigned int nCount, sub_00000001409E4DA0_Item* const* ppItems);   // 0x00000001409E4DA0

// 0x00000001409DA9B0
void Recorder_1409DA9B0::Handle(int nA, int nB, int nC, int nD, void* pE)
{
	sub_00000001409E4DA0((sub_00000001409E4DA0_Object*)this, (const sub_00000001409E4DA0_Table*)pTarget, nA, nB, nC, nD, (sub_00000001409E4DA0_Item*const*)pE);
}
