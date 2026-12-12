// A list head constructor: both links point back at the head itself.

class sub_00000001407C1C00
{
public:
    sub_00000001407C1C00();

    sub_00000001407C1C00* m_pNext;  // +0x00
    sub_00000001407C1C00* m_pPrev;  // +0x08
};

// 0x00000001407C1C00
sub_00000001407C1C00::sub_00000001407C1C00()
{
    m_pPrev = this;
    m_pNext = this;
}
