// Records a type-8 command (0x20 bytes) in the recorder's arena: the source's handle, a flag, a value and a byte
// option (the 0x140A4D110 shape).
struct Command_140A4D150
{
	int nType;              // +0x00
	int nSize;              // +0x04
	void* pHandle;          // +0x08
	int bFlag;              // +0x10
	float fValue;           // +0x14
	unsigned char nOption;  // +0x18
};

struct Arena_140A4D150
{
	void* Allocate(int nSize, int nAlignment);   // 0x0000000140A3AA20
};

struct Source_140A4D150
{
	char pad00[0x20];
	void* pHandle;          // +0x20
};

struct Recorder_140A4D150
{
	char pad00[0x20];
	Arena_140A4D150 tArena;   // +0x20

	void Record(const Source_140A4D150& tSource, bool bFlag, float fValue, unsigned char nOption);
};

// 0x0000000140A4D150
void Recorder_140A4D150::Record(const Source_140A4D150& tSource, bool bFlag, float fValue, unsigned char nOption)
{
	Command_140A4D150* pCommand = (Command_140A4D150*)tArena.Allocate(sizeof(Command_140A4D150), 8);
	pCommand->nType = 8;
	pCommand->nSize = sizeof(Command_140A4D150);
	pCommand->pHandle = tSource.pHandle;
	pCommand->bFlag = bFlag;
	pCommand->fValue = fValue;
	pCommand->nOption = nOption;
}
