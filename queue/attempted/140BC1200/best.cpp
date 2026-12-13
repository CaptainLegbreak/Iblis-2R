typedef unsigned long long size_t;
extern "C" size_t __cdecl strlen(const char* sz);
#pragma intrinsic(strlen)
const char* sub_00000001415483DC(int nCode);   // 0x00000001415483DC

struct String_140BC1200
{
    char buf[16];
    unsigned long long size;
    unsigned long long capacity;
    String_140BC1200(const char* sz) : size(0), capacity(15) { buf[0] = 0; Assign(sz, strlen(sz)); }
    String_140BC1200* Assign(const char* sz, unsigned long long nLength);   // 0x00000001407C3660
};
struct Category_140BC1200
{
    String_140BC1200 Message(int nCode) const;
};

// 0x0000000140BC1200
String_140BC1200 Category_140BC1200::Message(int nCode) const
{
    return String_140BC1200(sub_00000001415483DC(nCode));
}
