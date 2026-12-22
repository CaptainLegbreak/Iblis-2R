// ICU's uprv_compareInvAscii (common/uinvchar.cpp).

typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef int int32_t;
typedef int UChar32;

struct UDataSwapper;

extern "C" unsigned long long __cdecl strlen(const char* szText);
#pragma intrinsic(strlen)
extern "C" unsigned long long __cdecl wcslen(const wchar_t* szText);
#pragma intrinsic(wcslen)

extern const uint32_t g_000000014170A600[4];   // 0x000000014170A600

#define UCHAR_IS_INVARIANT(c) (((c) <= 0x7f) && (g_000000014170A600[(c) >> 5] & ((uint32_t)1 << (c & 0x1f))) != 0)

// Compares an invariant-character string of the swapper's output charset with a UTF-16 one.
// 0x00000001414349E0
int32_t uprv_compareInvAscii(const UDataSwapper* ds, const char* outString, int32_t outLength,
                             const wchar_t* localString, int32_t localLength)
{
    (void)ds;
    int32_t minLength;
    UChar32 c1, c2;
    uint8_t c;

    if (outString == nullptr || outLength < -1 || localString == nullptr || localLength < -1)
        return 0;

    if (outLength < 0)
        outLength = (int32_t)strlen(outString);
    if (localLength < 0)
        localLength = (int32_t)wcslen(localString);

    minLength = outLength < localLength ? outLength : localLength;

    while (minLength > 0)
    {
        c = (uint8_t)*outString++;
        if (UCHAR_IS_INVARIANT(c))
            c1 = c;
        else
            c1 = -1;

        c2 = *localString++;
        if (!UCHAR_IS_INVARIANT(c2))
            c2 = -2;

        if ((c1 -= c2) != 0)
            return c1;

        --minLength;
    }

    return outLength - localLength;
}
