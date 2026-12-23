struct sub_0000000140A33820_Desc
{
    char aUnk00[0x18];
    void* pData;                            // 0x18
    char aUnk20[4];
    unsigned int nFlags;                    // 0x24
    char aUnk28[4];
    unsigned int nCount;                    // 0x2C
};

class sub_0000000140A33820_Device
{
public:
    virtual void vfunc00(); virtual void vfunc01(); virtual void vfunc02(); virtual void vfunc03();
    virtual void vfunc04(); virtual void vfunc05(); virtual void vfunc06(); virtual void vfunc07();
    virtual void vfunc08(); virtual void vfunc09(); virtual void vfunc10(); virtual void vfunc11();
    virtual void vfunc12(); virtual void vfunc13(); virtual void vfunc14(); virtual void vfunc15();
    virtual void vfunc16(); virtual void vfunc17(); virtual void vfunc18();
    virtual void Submit(void* pSrc, unsigned int nSrcCount, void* pDst, unsigned int nDstCount, unsigned int nFormat); // +0x98
};

struct sub_0000000140A33820_Owner
{
    char aUnk00[0x30];
    sub_0000000140A33820_Device* pDevice;   // 0x30
};

extern const unsigned int g_00000001416708E0[];   // 0x00000001416708E0

// 0x0000000140A33820
void sub_0000000140A33820(sub_0000000140A33820_Owner* pThis, sub_0000000140A33820_Desc* pDst, sub_0000000140A33820_Desc* pSrc)
{
    pThis->pDevice->Submit(pSrc->pData, pSrc->nCount, pDst->pData, pDst->nCount, ((unsigned int*)g_00000001416708E0)[(unsigned char)(pSrc->nFlags >> 4)]);
}
