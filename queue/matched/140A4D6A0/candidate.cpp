struct Base_140A4D6A0
{
	virtual void Slot0();
	char pad08[0x18];
};

struct Listener_140A4D6A0
{
	virtual void Handle(int nA, int nB, int nC, int nD, void* pE) = 0;
};

class Recorder_140A4D6A0 : public Base_140A4D6A0, public Listener_140A4D6A0
{
public:
	void Handle(int nA, int nB, int nC, int nD, void* pE) override;

	char pad28[0x68];
	void* pTarget;   // +0x90
};

struct sub_0000000140A57A90_Object;
struct sub_0000000140A57A90_Table;
struct sub_0000000140A57A90_Item;
void sub_0000000140A57A90(sub_0000000140A57A90_Object* pObject, const sub_0000000140A57A90_Table* pTable, unsigned int nIndex, unsigned int nSlot, int nOffset, unsigned int nCount, sub_0000000140A57A90_Item* const* ppItems);   // 0x0000000140A57A90

// 0x0000000140A4D6A0
void Recorder_140A4D6A0::Handle(int nA, int nB, int nC, int nD, void* pE)
{
	sub_0000000140A57A90((sub_0000000140A57A90_Object*)this, (const sub_0000000140A57A90_Table*)pTarget, nA, nB, nC, nD, (sub_0000000140A57A90_Item*const*)pE);
}
