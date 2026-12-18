// Critical-section wrapper constructor: stores the global spin count, initialises the section with a spin count of
// 0x20 and registers it (0x140A3FE60). Written from the disassembly.

struct sub_000000014004A8D0_Object
{
    unsigned char aCriticalSection[0x28];            // +0x00  CRITICAL_SECTION
    int nSpinCount;                                  // +0x28
};

extern "C" __declspec(dllimport) int __stdcall InitializeCriticalSectionAndSpinCount(void* pCriticalSection, unsigned long nSpinCount);
void sub_0000000140A3FE60();   // 0x0000000140A3FE60
extern int g_0000000142293DC0;   // 0x0000000142293DC0

// 0x0000000140A3F220
sub_000000014004A8D0_Object* sub_0000000140A3F220(sub_000000014004A8D0_Object* pObject)
{
    pObject->nSpinCount = g_0000000142293DC0;
    InitializeCriticalSectionAndSpinCount(pObject, 0x20);
    sub_0000000140A3FE60();
    return pObject;
}
