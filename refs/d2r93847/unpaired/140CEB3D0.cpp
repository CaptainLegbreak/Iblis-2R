// Bounded string copy (ImStrncpy): copies at most nCount - 1 characters and always terminates. From Dear ImGui (MIT).

extern "C" char* __cdecl strncpy(char* szDest, const char* szSource, unsigned long long nCount);

// 0x0000000140CEB3D0
void sub_0000000140CEB3D0(char* szDest, const char* szSource, unsigned long long nCount)
{
    if (nCount < 1)
        return;
    if (nCount > 1)
        strncpy(szDest, szSource, nCount - 1);
    szDest[nCount - 1] = 0;
}
