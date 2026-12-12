// Stands for the compiler's dynamic initializer (??__E) of the array g_0000000141EBBC40: constructs each of its 4 elements.
inline void* operator new[](unsigned long long, void* pMemory) noexcept { return pMemory; }

class sub_0000000140646620
{
public:
    sub_0000000140646620();   // 0x0000000140646620
    int m_nValue;
};

extern sub_0000000140646620 g_0000000141EBBC40[4];   // 0x0000000141EBBC40

// 0x0000000140057580
void sub_0000000140057580()
{
    new (g_0000000141EBBC40) sub_0000000140646620[4];
}
