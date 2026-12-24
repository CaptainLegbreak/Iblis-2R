// A list head constructor: both links point back at the head itself.

class sub_00000001407513B0
{
public:
    sub_00000001407513B0();

    sub_00000001407513B0* m_pNext;  // +0x00
    sub_00000001407513B0* m_pPrev;  // +0x08
};

// 0x00000001407513B0
sub_00000001407513B0::sub_00000001407513B0()
{
    m_pPrev = this;
    m_pNext = this;
}
