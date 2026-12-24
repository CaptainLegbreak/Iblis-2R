// A list head constructor: both links point back at the head itself.

class sub_0000000140819EF0
{
public:
    sub_0000000140819EF0();

    sub_0000000140819EF0* m_pNext;  // +0x00
    sub_0000000140819EF0* m_pPrev;  // +0x08
};

// 0x0000000140819EF0
sub_0000000140819EF0::sub_0000000140819EF0()
{
    m_pNext = this;
    m_pPrev = this;
}
