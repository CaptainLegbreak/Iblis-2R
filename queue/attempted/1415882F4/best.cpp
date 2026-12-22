extern int common_dupenv_s(char**, unsigned long long*, const char*, int, void*, unsigned int); // 0x0000000141587F24
// 0x00000001415882F4
int _dupenv_s(char** pBuffer, unsigned long long* pSize, const char* name)
{
    return common_dupenv_s(pBuffer, pSize, name, 1, nullptr, 0);
}
