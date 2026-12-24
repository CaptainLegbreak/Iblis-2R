struct Base_1409DA9F0
{
	virtual void Slot0();
	char pad08[0x18];
};

struct Listener_1409DA9F0
{
	virtual void Handle(int nA, int nB, int nC, int nD, void* pE) = 0;
};

class Recorder_1409DA9F0 : public Base_1409DA9F0, public Listener_1409DA9F0
{
public:
	void Handle(int nA, int nB, int nC, int nD, void* pE) override;

	char pad28[0x68];
	void* pTarget;   // +0x90
};

struct Writer_1409E4E60;
struct Source_1409E4E60;
struct Item_1409E4E60;
void sub_00000001409E4E60(Writer_1409E4E60* pWriter, const Source_1409E4E60* pSource, unsigned int nSlot, unsigned int nOffset, int nBaseAdd, unsigned int nCount, const Item_1409E4E60* const* ppItems);   // 0x00000001409E4E60

// 0x00000001409DA9F0
void Recorder_1409DA9F0::Handle(int nA, int nB, int nC, int nD, void* pE)
{
	sub_00000001409E4E60((Writer_1409E4E60*)this, (const Source_1409E4E60*)pTarget, nA, nB, nC, nD, (const Item_1409E4E60*const*)pE);
}
