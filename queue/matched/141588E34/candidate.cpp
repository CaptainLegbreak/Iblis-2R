extern int _access_s(const char* path, int mode); // 0x0000000141588E48
// 0x0000000141588E34
int _access(const char* path, int mode)
{
    return _access_s(path, mode) == 0 ? 0 : -1;
}
