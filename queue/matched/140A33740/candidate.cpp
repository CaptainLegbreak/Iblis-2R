void sub_0000000140A38BA0(void* pLink);   // 0x0000000140A38BA0

class Target_140A33740
{
public:
	virtual void Unknown000() = 0; virtual void Unknown008() = 0; virtual void Unknown010() = 0; virtual void Unknown018() = 0;
	virtual void Unknown020() = 0; virtual void Unknown028() = 0; virtual void Unknown030() = 0; virtual void Unknown038() = 0;
	virtual void Unknown040() = 0; virtual void Unknown048() = 0; virtual void Unknown050() = 0; virtual void Unknown058() = 0;
	virtual void Unknown060() = 0; virtual void Unknown068() = 0; virtual void Unknown070() = 0; virtual void Unknown078() = 0;
	virtual void Unknown080() = 0; virtual void Unknown088() = 0; virtual void Unknown090() = 0; virtual void Unknown098() = 0;
	virtual void Unknown0A0() = 0; virtual void Unknown0A8() = 0; virtual void Unknown0B0() = 0; virtual void Unknown0B8() = 0;
	virtual void Unknown0C0() = 0; virtual void Unknown0C8() = 0; virtual void Unknown0D0() = 0; virtual void Unknown0D8() = 0;
	virtual void Unknown0E0() = 0; virtual void Unknown0E8() = 0; virtual void Unknown0F0() = 0; virtual void Unknown0F8() = 0;
	virtual void Unknown100() = 0; virtual void Unknown108() = 0; virtual void Unknown110() = 0; virtual void Unknown118() = 0;
	virtual void Unknown120() = 0; virtual void Unknown128() = 0; virtual void Unknown130() = 0; virtual void Unknown138() = 0;
	virtual void Unknown140() = 0; virtual void Unknown148() = 0; virtual void Unknown150() = 0; virtual void Unknown158() = 0;
	virtual void Unknown160() = 0; virtual void Unknown168() = 0; virtual void Unknown170() = 0;
	virtual void Call178(void* pData, int nFlag, float fValue, bool bOption, int nReserved, void* pReserved) = 0;
};

struct Source_140A33740
{
	char aUnknown00[8];
	void* pData;                            // 0x08
};

struct Owner_140A33740
{
	char aUnknown00[0x30];
	Target_140A33740* pTarget;              // 0x30
	char aUnknown38[8];
	void* pLink;                            // 0x40
};

// Settles the pending link, then forwards the request to the target's slot 0x178 with the last two arguments cleared.
// 0x0000000140A33740
void sub_0000000140A33740(Owner_140A33740* pThis, Source_140A33740* pSource, bool bFlag, float fValue, bool bOption)
{
	if (pThis->pLink)
		sub_0000000140A38BA0(pThis);
	pThis->pTarget->Call178(pSource->pData, bFlag, fValue, bOption, 0, 0);
}
