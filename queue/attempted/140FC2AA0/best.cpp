struct Key_140FC2AA0
{
    void* pValue;                           // 0x00
    int nA;                                 // 0x08
    int nB;                                 // 0x0C
};

struct Info_140FC2AA0
{
    void* pValue;                           // 0x00
    int nA;                                 // 0x08
    int nB;                                 // 0x0C
    int nCode;                              // 0x10
    int n14;                                // 0x14
    void* p18;                              // 0x18
    void* p20;                              // 0x20
};

void sub_0000000140FBF8D0(void* p1, void* p2, int n3, int n4, const Info_140FC2AA0& tInfo, void* p6);   // 0x0000000140FBF8D0

// 0x0000000140FC2AA0
void sub_0000000140FC2AA0(const Key_140FC2AA0& tKey, void* p1, void* p2, int n3, int n4)
{
    Info_140FC2AA0 tInfo;
    tInfo.pValue = tKey.pValue;
    tInfo.nA = tKey.nA;
    tInfo.nB = tKey.nB;
    tInfo.nCode = 0x22;
    sub_0000000140FBF8D0(p1, nullptr, n3, n4, tInfo, p2);
}
