// A list head constructor: both links point back at the head itself.

class sub_000000014088B2F0
{
public:
    sub_000000014088B2F0();

    sub_000000014088B2F0* m_pNext;  // +0x00
    sub_000000014088B2F0* m_pPrev;  // +0x08
};

// 0x000000014088B2F0
sub_000000014088B2F0::sub_000000014088B2F0()
{
    m_pNext = this;
    m_pPrev = this;
}
