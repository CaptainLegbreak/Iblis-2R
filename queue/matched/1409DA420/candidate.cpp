struct Command_1409DA420
{
	int nType;      // +0x00
	int nSize;      // +0x04
	void* pValue;   // +0x08
};

struct Arena_1409DA420
{
	void* Allocate(int nSize, int nAlignment);   // 0x00000001409C7D30
};

struct Source_1409DA420
{
	void* pFirst;   // +0x00
	void* pValue;   // +0x08
};

struct Recorder_1409DA420
{
	char pad00[0x20];
	Arena_1409DA420 tArena;   // +0x20

	void Record(const Source_1409DA420& tSource);
};

// 0x00000001409DA420
void Recorder_1409DA420::Record(const Source_1409DA420& tSource)
{
	Command_1409DA420* pCommand = (Command_1409DA420*)tArena.Allocate(sizeof(Command_1409DA420), 8);
	pCommand->nType = 0x3C;
	pCommand->nSize = sizeof(Command_1409DA420);
	pCommand->pValue = tSource.pValue;
}
