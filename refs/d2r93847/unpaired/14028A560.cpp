// Source/D2Client/UI/SkillDesc.cpp
// 32-bit size of a container: the 64-bit size at +0x08, with the "m_size <= uint32(-1)" check reported through
// 0x141231820. Written from the disassembly.

struct sub_000000014028A560_Container
{
    void* pData;                                     // +0x00
    unsigned long long m_size;                       // +0x08
};

void sub_0000000141231820(const char* szMessage);   // 0x0000000141231820

// 0x000000014028A560
unsigned int sub_000000014028A560(const sub_000000014028A560_Container* pContainer)
{
    if (!(pContainer->m_size <= 0xFFFFFFFFull))
    {
        sub_0000000141231820("BC_ASSERT: m_size <= uint32(-1)");
    }

    return static_cast<unsigned int>(pContainer->m_size);
}
