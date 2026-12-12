struct Value_140A4DBE0
{
	void* pFirst;    // +0x00
	void* pSecond;   // +0x08
};

struct Command_140A4DBE0
{
	int nType;               // +0x00
	int nSize;               // +0x04
	Value_140A4DBE0 tValue;  // +0x08
};

struct Arena_140A4DBE0
{
	void* Allocate(int nSize, int nAlignment);   // 0x0000000140A3AA20
};

struct Recorder_140A4DBE0
{
	char pad00[0x20];
	Arena_140A4DBE0 tArena;   // +0x20

	void Record(const Value_140A4DBE0& tValue);
};

// 0x0000000140A4DBE0
void Recorder_140A4DBE0::Record(const Value_140A4DBE0& tValue)
{
	Command_140A4DBE0* pCommand = (Command_140A4DBE0*)tArena.Allocate(sizeof(Command_140A4DBE0), 8);
	pCommand->nType = 0x25;
	pCommand->nSize = sizeof(Command_140A4DBE0);
	pCommand->tValue = tValue;
}
