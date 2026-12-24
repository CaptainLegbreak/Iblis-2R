// Records a type-0x22 command (0x20 bytes) in the recorder's arena: a handle, two values and a mode chosen by a
// flag (0x2A when set, 0x39 when clear).
struct Command_1409D90F0
{
	int nType;              // +0x00
	int nSize;              // +0x04
	void* pHandle;          // +0x08
	int nValue1;            // +0x10
	int nValue2;            // +0x14
	int nMode;              // +0x18
};

struct Arena_1409D90F0
{
	void* Allocate(int nSize, int nAlignment);   // 0x00000001409C7D30
};

struct Recorder_1409D90F0
{
	char pad00[0x40];
	Arena_1409D90F0 tArena;   // +0x40

	void Record(void* pHandle, int nValue1, int nValue2, bool bFlag);
};

// 0x00000001409D90F0
void Recorder_1409D90F0::Record(void* pHandle, int nValue1, int nValue2, bool bFlag)
{
	Command_1409D90F0* pCommand = (Command_1409D90F0*)tArena.Allocate(sizeof(Command_1409D90F0), 8);
	pCommand->nType = 0x22;
	pCommand->nSize = sizeof(Command_1409D90F0);
	pCommand->pHandle = pHandle;
	pCommand->nValue1 = nValue1;
	pCommand->nValue2 = nValue2;
	pCommand->nMode = !bFlag ? 0x39 : 0x2A;
}
