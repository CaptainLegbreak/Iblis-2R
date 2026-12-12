struct sub_0000000140A2BD50_Rect
{
    int nA;
    int nB;                                 // 0x04
    int nC;                                 // 0x08
    int nD;                                 // 0x0C
    int nE;                                 // 0x10
};

class sub_0000000140A2BD50_Device
{
public:
    virtual void vfunc00(); virtual void vfunc01(); virtual void vfunc02(); virtual void vfunc03();
    virtual void vfunc04(); virtual void vfunc05(); virtual void vfunc06(); virtual void vfunc07();
    virtual void vfunc08(); virtual void vfunc09(); virtual void vfunc10(); virtual void vfunc11();
    virtual void vfunc12();
    virtual void Set(int nA, int nB, int nC, int nD, int nE);   // +0x68
};

struct sub_0000000140A2BD50_Base
{
    char aUnk00[0x30];
    sub_0000000140A2BD50_Device* pDevice;   // 0x30
};

void sub_0000000140A38590(sub_0000000140A2BD50_Base* pBase);   // 0x0000000140A38590

// 0x0000000140A2BD50
void sub_0000000140A2BD50(char* pInterface, sub_0000000140A2BD50_Rect* pRect)
{
    sub_0000000140A2BD50_Base* pThis = reinterpret_cast<sub_0000000140A2BD50_Base*>(pInterface - 0x20);
    sub_0000000140A38590(pThis);
    pThis->pDevice->Set(pRect->nA, pRect->nB, pRect->nC, pRect->nD, pRect->nE);
}
