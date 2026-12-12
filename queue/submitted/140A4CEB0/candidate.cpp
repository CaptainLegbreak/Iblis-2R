struct Base_140A4CEB0
{
	virtual void Slot0();
	char pad08[0x18];
};

struct Listener_140A4CEB0
{
	virtual void Handle(int nA, int nB, int nC, int nD, void* pE) = 0;
};

class Recorder_140A4CEB0 : public Base_140A4CEB0, public Listener_140A4CEB0
{
public:
	void Handle(int nA, int nB, int nC, int nD, void* pE) override;

	char pad28[0x70];
	void* pTarget;   // +0x98
};

void sub_0000000140A57D10(Recorder_140A4CEB0* pRecorder, void* pTarget, int nA, int nB, int nC, int nD, void* pE);   // 0x0000000140A57D10

// 0x0000000140A4CEB0
void Recorder_140A4CEB0::Handle(int nA, int nB, int nC, int nD, void* pE)
{
	sub_0000000140A57D10(this, pTarget, nA, nB, nC, nD, pE);
}
