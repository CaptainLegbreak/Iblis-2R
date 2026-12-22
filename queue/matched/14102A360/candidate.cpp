extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
struct sub_000000014102A360_List
{
    void* m_p0;
    void* m_p8;
    void* m_p10;
    void* m_p18;
    void* m_p20;
    sub_000000014102A360_List()
    {
        m_p0 = 0;
        _ReadWriteBarrier();   // non-original: keeps the stores around it apart
        m_p8 = 0;
        m_p10 = 0;
        m_p18 = 0;
        m_p20 = 0;
    }
};
class sub_000000014102A360_Object
{
  public:
    sub_000000014102A360_Object(void* pFirst, void* pSecond, int nThird);
    sub_000000014102A360_List m_list;
    void* m_pFirst;
    void* m_pSecond;
    int m_nThird;
};

// 0x000000014102A360
sub_000000014102A360_Object::sub_000000014102A360_Object(void* pFirst, void* pSecond, int nThird)
    : m_pFirst(pFirst), m_pSecond(pSecond), m_nThird(nThird)
{
}
