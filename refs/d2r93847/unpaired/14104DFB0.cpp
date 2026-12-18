// Adds to the counter nIndex of the array at +0x228 the value 0x141044C80 gives for nValue and 0x14104C1F0's
// result. Written from the disassembly.

struct sub_000000014104C1C0_Object;

struct sub_000000014104DFB0_Object
{
    char _unk0x000[0x228];
    int* pCounters;                                  // +0x228
};

int sub_000000014104C1F0(sub_000000014104C1C0_Object* pObject);   // 0x000000014104C1F0
int sub_0000000141044C80(int nValue, int nScale);   // 0x0000000141044C80

// 0x000000014104DFB0
void sub_000000014104DFB0(sub_000000014104DFB0_Object* pObject, unsigned int nIndex, int nValue)
{
    int* pCounter = &pObject->pCounters[nIndex];
    *pCounter += sub_0000000141044C80(nValue, sub_000000014104C1F0(reinterpret_cast<sub_000000014104C1C0_Object*>(pObject)));
}
