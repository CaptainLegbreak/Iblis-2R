// Records a type-0x22 command (0x20 bytes) in the recorder's arena: a handle, two values and a mode chosen by a
// flag (0x2A when set, 0x39 when clear).
struct Command_140A4BDE0
{
	int nType;              // +0x00
	int nSize;              // +0x04
	void* pHandle;          // +0x08
	int nValue1;            // +0x10
	int nValue2;            // +0x14
	int nMode;              // +0x18
};

struct Arena_140A4BDE0
{
	void* Allocate(int nSize, int nAlignment);   // 0x0000000140A3AA20
};

struct Recorder_140A4BDE0
{
	char pad00[0x40];
	Arena_140A4BDE0 tArena;   // +0x40

	void Record(void* pHandle, int nValue1, int nValue2, bool bFlag);
};

// 0x0000000140A4BDE0
void Recorder_140A4BDE0::Record(void* pHandle, int nValue1, int nValue2, bool bFlag)
{
	Command_140A4BDE0* pCommand = (Command_140A4BDE0*)tArena.Allocate(sizeof(Command_140A4BDE0), 8);
	pCommand->nType = 0x22;
	pCommand->nSize = sizeof(Command_140A4BDE0);
	pCommand->pHandle = pHandle;
	pCommand->nValue1 = nValue1;
	pCommand->nValue2 = nValue2;
	pCommand->nMode = !bFlag ? 0x39 : 0x2A;
}
