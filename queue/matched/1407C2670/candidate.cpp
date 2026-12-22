extern "C" void* memcpy(void*, const void*, unsigned long long); // 0x00000001415714E0
// 0x00000001407C2670
char* sub_00000001407C2670(void* self, const char* first, const char* last, char def, char* dest)
{
    memcpy(dest, first, last - first);
    return const_cast<char*>(last);
}
