struct Value_1409DAEF0
{
	void* pFirst;    // +0x00
	void* pSecond;   // +0x08
};

struct Command_1409DAEF0
{
	int nType;               // +0x00
	int nSize;               // +0x04
	Value_1409DAEF0 tValue;  // +0x08
};

struct Arena_1409DAEF0
{
	void* Allocate(int nSize, int nAlignment);   // 0x00000001409C7D30
};

struct Recorder_1409DAEF0
{
	char pad00[0x20];
	Arena_1409DAEF0 tArena;   // +0x20

	void Record(const Value_1409DAEF0& tValue);
};

// 0x00000001409DAEF0
void Recorder_1409DAEF0::Record(const Value_1409DAEF0& tValue)
{
	Command_1409DAEF0* pCommand = (Command_1409DAEF0*)tArena.Allocate(sizeof(Command_1409DAEF0), 8);
	pCommand->nType = 0x25;
	pCommand->nSize = sizeof(Command_1409DAEF0);
	pCommand->tValue = tValue;
}
