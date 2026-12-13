struct Effect_140DE3FC0
{
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Slot4();
	virtual void Slot5();
	virtual void Slot6();
	virtual void Slot7();
	virtual void Release(int nFlags);
};

struct Owner_140DE3FC0
{
	virtual void Slot00();
	virtual void Slot01();
	virtual void Slot02();
	virtual void Slot03();
	virtual void Slot04();
	virtual void Slot05();
	virtual void Slot06();
	virtual void Slot07();
	virtual void Slot08();
	virtual void Slot09();
	virtual void Slot10();
	virtual void Slot11();
	virtual void Slot12();
	virtual int Shutdown();

	char pad008[0x250];
	Effect_140DE3FC0* pEffect;   // +0x258

	int Close();
};

// 0x0000000140DE3FC0
int Owner_140DE3FC0::Close()
{
	int nResult = Shutdown();
	if (nResult)
		return nResult;
	if (pEffect)
	{
		pEffect->Release(0);
		pEffect = nullptr;
	}
	return 0;
}
