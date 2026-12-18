// Forwards the text range [pBegin, pEnd) (length 0 when pEnd is null) with the last entry of the int stack at
// +0xC8/+0xC0 to 0x140CEB270. Written from the disassembly.

struct sub_0000000140CEA220_Object
{
    char _unk0x00[0xC0];
    int nCount;                                      // +0xC0
    char _unk0xC4[0x4];
    int* pValues;                                    // +0xC8
};

void sub_0000000140CEB270(const char* pText, long long nLength, int nValue);   // 0x0000000140CEB270

// 0x0000000140CEA220
void sub_0000000140CEA220(sub_0000000140CEA220_Object* pObject, const char* pBegin, const char* pEnd)
{
    sub_0000000140CEB270(pBegin, pEnd ? pEnd - pBegin : 0, pObject->pValues[pObject->nCount - 1]);
}
