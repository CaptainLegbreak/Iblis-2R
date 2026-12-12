struct Base_140A4D760
{
	virtual void Slot0();
	char pad08[0x18];
};

struct Listener_140A4D760
{
	virtual void Handle(int nA, int nB, int nC, int nD, void* pE) = 0;
};

class Recorder_140A4D760 : public Base_140A4D760, public Listener_140A4D760
{
public:
	void Handle(int nA, int nB, int nC, int nD, void* pE) override;

	char pad28[0x68];
	void* pTarget;   // +0x90
};

void sub_0000000140A57D10(Recorder_140A4D760* pRecorder, void* pTarget, int nA, int nB, int nC, int nD, void* pE);   // 0x0000000140A57D10

// 0x0000000140A4D760
void Recorder_140A4D760::Handle(int nA, int nB, int nC, int nD, void* pE)
{
	sub_0000000140A57D10(this, pTarget, nA, nB, nC, nD, pE);
}
