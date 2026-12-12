extern "C" unsigned long long strlen(const char* sz);
void* sub_00000001407C3660(void* p, const char* sz, unsigned long long nLength);   // 0x00000001407C3660

// 0x00000001407C3640
void* sub_00000001407C3640(void* p, const char* sz)
{
    return sub_00000001407C3660(p, sz, strlen(sz));
}
