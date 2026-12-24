struct Command_1409D9740
{
	int nType;      // +0x00
	int nSize;      // +0x04
	void* pData;    // +0x08
};

struct Arena_1409D9740
{
	void* Allocate(int nSize, int nAlignment);   // 0x00000001409C7D30
};

struct Recorder_1409D9740
{
	char pad00[0x40];
	Arena_1409D9740 tArena;   // +0x40

	void Record(void* pData);
};

// 0x00000001409D9740
void Recorder_1409D9740::Record(void* pData)
{
	Command_1409D9740* pCommand = (Command_1409D9740*)tArena.Allocate(sizeof(Command_1409D9740), 8);
	pCommand->nType = 0x2F;
	pCommand->nSize = sizeof(Command_1409D9740);
	pCommand->pData = pData;
}
