// Stands for the compiler's dynamic initializer (??__E) of the array g_0000000141EBBBC8: constructs each of its 5 elements.
inline void* operator new[](unsigned long long, void* pMemory) noexcept { return pMemory; }

class sub_0000000140646620
{
public:
    sub_0000000140646620();   // 0x0000000140646620
    int m_nValue;
};

extern sub_0000000140646620 g_0000000141EBBBC8[5];   // 0x0000000141EBBBC8

// 0x00000001400575C0
void sub_00000001400575C0()
{
    new (g_0000000141EBBBC8) sub_0000000140646620[5];
}
