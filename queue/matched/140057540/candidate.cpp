// Stands for the compiler's dynamic initializer (??__E) of the array g_0000000141DCC8B0: constructs each of its 16 elements.
inline void* operator new[](unsigned long long, void* pMemory) noexcept { return pMemory; }

class sub_00000001405ABDB0
{
public:
    sub_00000001405ABDB0();   // 0x00000001405ABDB0
    int m_nValue;
};

extern sub_00000001405ABDB0 g_0000000141DCC8B0[16];   // 0x0000000141DCC8B0

// 0x0000000140057540
void sub_0000000140057540()
{
    new (g_0000000141DCC8B0) sub_00000001405ABDB0[16];
}
