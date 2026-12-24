extern int _access_s(const char* path, int mode); // 0x00000001414FA728
// 0x00000001414FA714
int _access(const char* path, int mode)
{
    return _access_s(path, mode) == 0 ? 0 : -1;
}
