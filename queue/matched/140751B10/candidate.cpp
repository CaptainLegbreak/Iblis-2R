extern "C" void* memcpy(void*, const void*, unsigned long long); // 0x00000001414E2EA0
// 0x0000000140751B10
char* sub_0000000140751B10(void* self, const char* first, const char* last, char* dest)
{
    memcpy(dest, first, last - first);
    return const_cast<char*>(last);
}
