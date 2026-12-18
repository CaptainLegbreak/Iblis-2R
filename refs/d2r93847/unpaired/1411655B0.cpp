// SComp.cpp: bzip2's required error callback; reports the bzlib error code as fatal (line 1687).

[[noreturn]] void sub_000000014123D190(const char* szFile, int nLine, const char* szFormat, ...);   // 0x000000014123D190

// 0x00000001411655B0
extern "C" [[noreturn]] void bz_internal_error(int nErrorCode)
{
    sub_000000014123D190("Storm\\Archive\\src\\MPQ\\SComp.cpp", 0x697, "Error inside bzlib: %d", nErrorCode);
}
