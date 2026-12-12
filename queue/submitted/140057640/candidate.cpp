// Stands for the compiler's dynamic initializer (??__E) of the array g_0000000141EBBC80: constructs each of its 16 elements.
inline void* operator new[](unsigned long long, void* pMemory) noexcept { return pMemory; }

class sub_000000014061B590
{
public:
    sub_000000014061B590();   // 0x000000014061B590
    int m_nValue;
};

extern sub_000000014061B590 g_0000000141EBBC80[16];   // 0x0000000141EBBC80

// 0x0000000140057640
void sub_0000000140057640()
{
    new (g_0000000141EBBC80) sub_000000014061B590[16];
}
