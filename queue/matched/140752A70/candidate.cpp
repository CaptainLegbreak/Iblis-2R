extern "C" unsigned long long strlen(const char* sz);
void* sub_0000000140752A90(void* p, const char* sz, unsigned long long nLength);   // 0x0000000140752A90

// 0x0000000140752A70
void* sub_0000000140752A70(void* p, const char* sz)
{
    return sub_0000000140752A90(p, sz, strlen(sz));
}
