struct Base_140A4D6E0
{
	virtual void Slot0();
	char pad08[0x18];
};

struct Listener_140A4D6E0
{
	virtual void Handle(int nA, int nB, int nC, int nD, void* pE) = 0;
};

class Recorder_140A4D6E0 : public Base_140A4D6E0, public Listener_140A4D6E0
{
public:
	void Handle(int nA, int nB, int nC, int nD, void* pE) override;

	char pad28[0x68];
	void* pTarget;   // +0x90
};

struct Writer_140A57B50;
struct Source_140A57B50;
struct Item_140A57B50;
void sub_0000000140A57B50(Writer_140A57B50* pWriter, const Source_140A57B50* pSource, unsigned int nSlot, unsigned int nOffset, int nBaseAdd, unsigned int nCount, const Item_140A57B50* const* ppItems);   // 0x0000000140A57B50

// 0x0000000140A4D6E0
void Recorder_140A4D6E0::Handle(int nA, int nB, int nC, int nD, void* pE)
{
	sub_0000000140A57B50((Writer_140A57B50*)this, (const Source_140A57B50*)pTarget, nA, nB, nC, nD, (const Item_140A57B50*const*)pE);
}
