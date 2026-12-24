// Records a type-8 command (0x20 bytes) in the recorder's arena: the source's handle, a flag, a value and a byte
// option (the 0x1409DA420 shape).
struct Command_1409DA460
{
	int nType;              // +0x00
	int nSize;              // +0x04
	void* pHandle;          // +0x08
	int bFlag;              // +0x10
	float fValue;           // +0x14
	unsigned char nOption;  // +0x18
};

struct Arena_1409DA460
{
	void* Allocate(int nSize, int nAlignment);   // 0x00000001409C7D30
};

struct Source_1409DA460
{
	char pad00[0x20];
	void* pHandle;          // +0x20
};

struct Recorder_1409DA460
{
	char pad00[0x20];
	Arena_1409DA460 tArena;   // +0x20

	void Record(const Source_1409DA460& tSource, bool bFlag, float fValue, unsigned char nOption);
};

// 0x00000001409DA460
void Recorder_1409DA460::Record(const Source_1409DA460& tSource, bool bFlag, float fValue, unsigned char nOption)
{
	Command_1409DA460* pCommand = (Command_1409DA460*)tArena.Allocate(sizeof(Command_1409DA460), 8);
	pCommand->nType = 8;
	pCommand->nSize = sizeof(Command_1409DA460);
	pCommand->pHandle = tSource.pHandle;
	pCommand->bFlag = bFlag;
	pCommand->fValue = fValue;
	pCommand->nOption = nOption;
}
