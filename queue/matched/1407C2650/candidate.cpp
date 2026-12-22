extern "C" void* memcpy(void*, const void*, unsigned long long); // 0x00000001415714E0
// 0x00000001407C2650
char* sub_00000001407C2650(void* self, const char* first, const char* last, char* dest)
{
    memcpy(dest, first, last - first);
    return const_cast<char*>(last);
}
