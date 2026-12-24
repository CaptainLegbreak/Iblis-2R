struct sub_00000001409B9840_Rect
{
    int nA;
    int nB;                                 // 0x04
    int nC;                                 // 0x08
    int nD;                                 // 0x0C
    int nE;                                 // 0x10
};

class sub_00000001409B9840_Device
{
public:
    virtual void vfunc00(); virtual void vfunc01(); virtual void vfunc02(); virtual void vfunc03();
    virtual void vfunc04(); virtual void vfunc05(); virtual void vfunc06(); virtual void vfunc07();
    virtual void vfunc08(); virtual void vfunc09(); virtual void vfunc10(); virtual void vfunc11();
    virtual void vfunc12();
    virtual void Set(int nA, int nB, int nC, int nD, int nE);   // +0x68
};

struct Owner_1409C5DD0
{
    char aUnk00[0x30];
    sub_00000001409B9840_Device* pDevice;   // 0x30
};

void sub_00000001409C5DD0(Owner_1409C5DD0* pOwner);   // 0x00000001409C5DD0

// 0x00000001409B9840
int sub_00000001409B9840(Owner_1409C5DD0* pThis, sub_00000001409B9840_Rect* pRect)
{
    sub_00000001409C5DD0(pThis);
    pThis->pDevice->Set(pRect->nA, pRect->nB, pRect->nC, pRect->nD, pRect->nE);
    return -1;
}
