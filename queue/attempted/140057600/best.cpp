// Stands for the compiler's dynamic initializer (??__E) of the array g_0000000141EBBBF0: constructs each of its 5 elements.
inline void* operator new[](unsigned long long, void* pMemory) noexcept { return pMemory; }

class sub_0000000140646620
{
public:
    sub_0000000140646620();   // 0x0000000140646620
    int m_nValue;
};

extern sub_0000000140646620 g_0000000141EBBBF0[5];   // 0x0000000141EBBBF0

// 0x0000000140057600
void sub_0000000140057600()
{
    new (g_0000000141EBBBF0) sub_0000000140646620[5];
}
