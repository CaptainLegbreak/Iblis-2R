void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

// Log callback for the PopcornFX runtime: maps its severity to a log level and writes the message under "Popcorn".
// 0x00000001408BDF80
void sub_00000001408BDF80(void* pContext, int nSeverity, void* pUnused, const char* szMessage)
{
    int aLevels[7] = { 1, 2, 3, 4, 5, 5, 0 };
    sub_0000000140B57020("Popcorn", aLevels[nSeverity], "<>", 0, "%s", szMessage);
}
