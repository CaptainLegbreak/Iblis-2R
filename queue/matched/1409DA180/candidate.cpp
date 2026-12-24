struct Base_1409DA180
{
	virtual void Slot0();
	char pad08[0x18];
};

struct Listener_1409DA180
{
	virtual void Handle(int nA, int nB, int nC, int nD, void* pE) = 0;
};

class Recorder_1409DA180 : public Base_1409DA180, public Listener_1409DA180
{
public:
	void Handle(int nA, int nB, int nC, int nD, void* pE) override;

	char pad28[0x70];
	void* pTarget;   // +0x98
};

struct Writer_1409E4F40;
struct Source_1409E4F40;
struct Item_1409E4F40;
void sub_00000001409E4F40(Writer_1409E4F40* pWriter, const Source_1409E4F40* pSource, unsigned int nSlot, unsigned int nOffset, int nBaseAdd, unsigned int nCount, const Item_1409E4F40* pItems);   // 0x00000001409E4F40

// 0x00000001409DA180
void Recorder_1409DA180::Handle(int nA, int nB, int nC, int nD, void* pE)
{
	sub_00000001409E4F40((Writer_1409E4F40*)this, (const Source_1409E4F40*)pTarget, nA, nB, nC, nD, (const Item_1409E4F40*)pE);
}
