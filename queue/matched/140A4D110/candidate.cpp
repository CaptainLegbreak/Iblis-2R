struct Command_140A4D110
{
	int nType;      // +0x00
	int nSize;      // +0x04
	void* pValue;   // +0x08
};

struct Arena_140A4D110
{
	void* Allocate(int nSize, int nAlignment);   // 0x0000000140A3AA20
};

struct Source_140A4D110
{
	void* pFirst;   // +0x00
	void* pValue;   // +0x08
};

struct Recorder_140A4D110
{
	char pad00[0x20];
	Arena_140A4D110 tArena;   // +0x20

	void Record(const Source_140A4D110& tSource);
};

// 0x0000000140A4D110
void Recorder_140A4D110::Record(const Source_140A4D110& tSource)
{
	Command_140A4D110* pCommand = (Command_140A4D110*)tArena.Allocate(sizeof(Command_140A4D110), 8);
	pCommand->nType = 0x3C;
	pCommand->nSize = sizeof(Command_140A4D110);
	pCommand->pValue = tSource.pValue;
}
