struct Record_14102A2D0
{
    void* pUnused00;                // 0x00
    void* pUnused08;                // 0x08
    void* pUnused10;                // 0x10
    void* pUnused18;                // 0x18
    void* pUnused20;                // 0x20
    void* pFirst;                   // 0x28
    void* pSecond;                  // 0x30
    void* pThird;                   // 0x38
    void* pFourth;                  // 0x40
    int nValue;                     // 0x48
    void* pFifth;                   // 0x50
    void* pSixth;                   // 0x58
    int nState;                     // 0x60
    int nIndex;                     // 0x64

    Record_14102A2D0(void* pFirstIn, void* pSecondIn, void* pThirdIn, void* pFourthIn, int nValueIn, void* pFifthIn,
                     void* pSixthIn);
};

// 0x000000014102A2D0
Record_14102A2D0::Record_14102A2D0(void* pFirstIn, void* pSecondIn, void* pThirdIn, void* pFourthIn, int nValueIn,
                                   void* pFifthIn, void* pSixthIn)
    : pUnused00(nullptr), pUnused08(nullptr), pUnused10(nullptr), pUnused18(nullptr), pUnused20(nullptr),
      pFirst(pFirstIn), pSecond(pSecondIn), pThird(pThirdIn), pFourth(pFourthIn), nValue(nValueIn),
      pFifth(pFifthIn), pSixth(pSixthIn), nState(0), nIndex(-1)
{
}
