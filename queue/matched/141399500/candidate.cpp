// A constructor that zeroes two 32-bit members; MSVC merges the two stores into xor eax,eax / mov [rcx],rax.
// A single 64-bit member set to 0 gives mov qword ptr [rcx],0 instead.

class sub_0000000141399500
{
public:
    sub_0000000141399500();

    int m_nFirst;                   // +0x00
    int m_nSecond;                  // +0x04
};

// 0x0000000141399500
sub_0000000141399500::sub_0000000141399500()
    : m_nFirst(0), m_nSecond(0)
{
}
