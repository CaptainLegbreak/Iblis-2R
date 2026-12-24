struct Base_1409DA1C0
{
	virtual void Slot0();
	char pad08[0x18];
};

struct Listener_1409DA1C0
{
	virtual void Handle(int nA, int nB, int nC, int nD, void* pE) = 0;
};

class Recorder_1409DA1C0 : public Base_1409DA1C0, public Listener_1409DA1C0
{
public:
	void Handle(int nA, int nB, int nC, int nD, void* pE) override;

	char pad28[0x70];
	void* pTarget;   // +0x98
};

struct sub_00000001409E5020_Object;
struct sub_00000001409E5020_Table;
struct sub_00000001409E5020_Item;
void sub_00000001409E5020(sub_00000001409E5020_Object* pObject, const sub_00000001409E5020_Table* pTable, unsigned int nIndex, unsigned int nSlot, int nOffset, unsigned int nCount, sub_00000001409E5020_Item* const* ppItems);   // 0x00000001409E5020

// 0x00000001409DA1C0
void Recorder_1409DA1C0::Handle(int nA, int nB, int nC, int nD, void* pE)
{
	sub_00000001409E5020((sub_00000001409E5020_Object*)this, (const sub_00000001409E5020_Table*)pTarget, nA, nB, nC, nD, (sub_00000001409E5020_Item*const*)pE);
}
