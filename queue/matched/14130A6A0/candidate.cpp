// A constructor that zeroes two 32-bit members; MSVC merges the two stores into xor eax,eax / mov [rcx],rax.
// A single 64-bit member set to 0 gives mov qword ptr [rcx],0 instead.

class sub_000000014130A6A0
{
public:
    sub_000000014130A6A0();

    int m_nFirst;                   // +0x00
    int m_nSecond;                  // +0x04
};

// 0x000000014130A6A0
sub_000000014130A6A0::sub_000000014130A6A0()
    : m_nFirst(0), m_nSecond(0)
{
}
