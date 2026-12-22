template<class T, class I> __forceinline T& At1(T* p, I i) { return p[i]; }
template<class T, class I> __forceinline T& At2(I i, T* p) { return p[i]; }
template<class T, class I> __forceinline T& At3(T* const& p, const I& i) { return p[i]; }
template<class T, class I> __forceinline T& At4(T* p, I i) { return *(T*)((unsigned long long)p + i * sizeof(T)); }
template<class T, class I> __forceinline T& At5(T* p, I i) { return *(T*)(i * sizeof(T) + (unsigned long long)p); }
template<class T, class I> __forceinline T& At6(T* p, I i) { T* q = p; q += i; return *q; }
template<class T, class I> __forceinline T& At7(T* p, I i) { const unsigned long long n = i * sizeof(T); return *(T*)((char*)p + n); }
template<class T, class I> __forceinline T& At8(T* p, I i) { const long long n = (long long)i; T* const q = p; return *(n + q); }
template<class T> struct AtS { T* b; __forceinline T& operator[](unsigned long long i) const { return b[i]; } };
template<class T, class I> __forceinline T& At9(T* p, I i) { AtS<T> s = { p }; return s[i]; }
template<class T, class I> __forceinline T& AtA(T* p, I i) { AtS<T> s; s.b = p; const AtS<T>& r = s; return r[(long long)i]; }
template<class T, class I> __forceinline T& AtB(T* p, I i) { long long n = (long long)i; long long& r = n; return p[r]; }
template<class T, class I> __forceinline T& AtC(T* p, I i) { T* q = p; T*& r = q; return r[i]; }
template<class T, class I> __forceinline T& AtD(T* p, I i) { const T* q = p + i; return *(T*)q; }
template<class T, class I> __forceinline T& AtE(T* p, I i) { return *(T*)((char*)p - (-(long long)i * (long long)sizeof(T))); }
template<class T, class I> __forceinline T& AtF(T* p, I i) { union { T* q; unsigned long long n; } u; u.q = p; u.n += i * sizeof(T); return *u.q; }
typedef unsigned long long size_t;
extern "C" size_t strlen(const char* szText);
#pragma intrinsic(strlen)

extern int gbWritingCrashReport;                                               // 0x0000000141EF818C
extern volatile size_t gnSourcePathLength;                                   // 0x0000000141F6FE60
extern const char g_00000001415F6C40[];                                      // 0x00000001415F6C40
extern const char g_0000000141753ED0[];                                      // 0x0000000141753ED0
void sub_00000001407D03D0(const char* szLogName, const char* szFormat, ...); // 0x00000001407D03D0

// Logs a source location when logging is on: strips the build's source-root prefix from the file name (its length
// is measured once from an empty root in this build), then writes file, line and the message.
// 0x00000001407C03C0
int sub_00000001407C03C0(const char* szFile, int nLine, const char* szMessage)
{
    if (gbWritingCrashReport)
    {
        size_t nRootLength = gnSourcePathLength;
        if (!nRootLength)
        {
            nRootLength = strlen("");
            gnSourcePathLength = nRootLength;
        }
        const char* szShort = strlen(szFile) > nRootLength ? (&AtA(szFile, nRootLength)) : szFile;
        sub_00000001407D03D0(g_00000001415F6C40, g_0000000141753ED0, szShort, nLine, szMessage);
        return 1;
    }
    return 0;
}
