struct Base_140A4CE70
{
	virtual void Slot0();
	char pad08[0x18];
};

struct Listener_140A4CE70
{
	virtual void Handle(int nA, int nB, int nC, int nD, void* pE) = 0;
};

class Recorder_140A4CE70 : public Base_140A4CE70, public Listener_140A4CE70
{
public:
	void Handle(int nA, int nB, int nC, int nD, void* pE) override;

	char pad28[0x70];
	void* pTarget;   // +0x98
};

struct Writer_140A57C30;
struct Source_140A57C30;
struct Item_140A57C30;
void sub_0000000140A57C30(Writer_140A57C30* pWriter, const Source_140A57C30* pSource, unsigned int nSlot, unsigned int nOffset, int nBaseAdd, unsigned int nCount, const Item_140A57C30* pItems);   // 0x0000000140A57C30

// 0x0000000140A4CE70
void Recorder_140A4CE70::Handle(int nA, int nB, int nC, int nD, void* pE)
{
	sub_0000000140A57C30((Writer_140A57C30*)this, (const Source_140A57C30*)pTarget, nA, nB, nC, nD, (const Item_140A57C30*)pE);
}
