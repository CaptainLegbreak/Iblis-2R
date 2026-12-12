// Stands for the compiler's dynamic initializer (??__E) of the array g_0000000141EBBB70: constructs each of its 16 elements.
inline void* operator new[](unsigned long long, void* pMemory) noexcept { return pMemory; }

class sub_000000014061B590
{
public:
    sub_000000014061B590();   // 0x000000014061B590
    int m_nValue;
};

extern sub_000000014061B590 g_0000000141EBBB70[16];   // 0x0000000141EBBB70

// 0x0000000140057680
void sub_0000000140057680()
{
    new (g_0000000141EBBB70) sub_000000014061B590[16];
}
