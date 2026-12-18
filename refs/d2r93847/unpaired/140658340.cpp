// D2Prism.cpp: looks up the entry for the flag 0x1433ED6B0 in the settings block (+0x2E60) of 0x140E21140's object
// and returns its first pointer. Written from the disassembly.

extern bool g_00000001433ED6B0;   // 0x00000001433ED6B0
unsigned char* sub_0000000140E21140();   // 0x0000000140E21140
void** sub_0000000140F1A810(void* pTable, int nKey, bool bCreate);   // 0x0000000140F1A810

// 0x0000000140658340
void* sub_0000000140658340()
{
    const int nKey = g_00000001433ED6B0 != 0;
    return *sub_0000000140F1A810(sub_0000000140E21140() + 0x2E60, nKey, true);
}
