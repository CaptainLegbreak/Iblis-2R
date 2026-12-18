// 0x0000000140ED7D20  registers a "Frame" entry for the value, then hands it to the object 0x140F13780 returns
// D2R-only (unidentified, next to 0x140ED7DA0). The first parameter is not used.

void sub_0000000140F113C0(void* pValue, int nIndex, const char* szName);   // 0x0000000140F113C0
void* sub_0000000140F13780();   // 0x0000000140F13780
// iblis: differs takes no argument: here it is called right after another call with rcx not reloaded, so the verified caller 0x140ED7DA0's pObject is only the untouched register
void sub_0000000140F12A50(void* pTarget, void* pValue);   // 0x0000000140F12A50

// 0x0000000140ED7D20
void sub_0000000140ED7D20(void* pUnused, void* pValue)
{
    sub_0000000140F113C0(pValue, -1, "Frame");
    void* pTarget = sub_0000000140F13780();
    sub_0000000140F12A50(pTarget, pValue);
}
