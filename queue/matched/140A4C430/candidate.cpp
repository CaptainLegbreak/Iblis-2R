struct Command_140A4C430
{
	int nType;      // +0x00
	int nSize;      // +0x04
	void* pData;    // +0x08
};

struct Arena_140A4C430
{
	void* Allocate(int nSize, int nAlignment);   // 0x0000000140A3AA20
};

struct Recorder_140A4C430
{
	char pad00[0x40];
	Arena_140A4C430 tArena;   // +0x40

	void Record(void* pData);
};

// 0x0000000140A4C430
void Recorder_140A4C430::Record(void* pData)
{
	Command_140A4C430* pCommand = (Command_140A4C430*)tArena.Allocate(sizeof(Command_140A4C430), 8);
	pCommand->nType = 0x2F;
	pCommand->nSize = sizeof(Command_140A4C430);
	pCommand->pData = pData;
}
