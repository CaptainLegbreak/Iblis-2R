typedef char* sub_00000001400E7CD0_Args;

void* sub_000000014005F3D0();   // 0x000000014005F3D0
int sub_000000014157A6F0(unsigned long long nOptions, char* pBuffer, unsigned long long nCount, const char* pFormat, void* pLocale, sub_00000001400E7CD0_Args args);   // 0x000000014157A6F0
// iblis: differs the formatter takes options, buffer, count, format, locale and the argument list; the other declaration was generated from a tail call that only forwards them

// Formats with a locale into a buffer of the given size (legacy null termination), returning -1 on failure.
// 0x00000001400E7CD0
int sub_00000001400E7CD0(char* pBuffer, unsigned long long nCount, const char* pFormat, void* pLocale, sub_00000001400E7CD0_Args args)
// iblis: differs the third and fourth parameters are the format and the locale, as the call to the formatter shows
{
    int nResult = sub_000000014157A6F0(*static_cast<unsigned long long*>(sub_000000014005F3D0()) | 1, pBuffer, nCount, pFormat, pLocale, args);
    return nResult < 0 ? -1 : nResult;
}
