extern "C" int __cdecl strcmp(const char* a, const char* b);
#pragma intrinsic(strcmp)

struct Less_140AE73A0
{
    int Compare(const char* a, const char* b) const;
};

// 0x0000000140AE73A0
int Less_140AE73A0::Compare(const char* a, const char* b) const
{
    return strcmp(a, b);
}
