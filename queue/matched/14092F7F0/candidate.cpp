void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

// Log callback for the PopcornFX runtime: maps its severity to a log level and writes the message under "Popcorn".
// 0x000000014092F7F0
void sub_000000014092F7F0(void* pContext, int nSeverity, void* pUnused, const char* szMessage)
{
    int aLevels[7] = { 1, 2, 3, 4, 5, 5, 0 };
    sub_0000000140BD1C10("Popcorn", aLevels[nSeverity], "<>", 0, "%s", szMessage);
}
