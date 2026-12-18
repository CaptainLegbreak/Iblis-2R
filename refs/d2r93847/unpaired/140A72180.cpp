// Constructor: keeps the object and the value 0x140A3D030 reads from it. Written from the disassembly as a plain
// function.

struct sub_0000000140A72180_Self
{
    void* pObject;                                   // +0x00
    int nValue;                                      // +0x08
};

int sub_0000000140A3D030(void* pObject);   // 0x0000000140A3D030

// 0x0000000140A72180
sub_0000000140A72180_Self* sub_0000000140A72180(sub_0000000140A72180_Self* pSelf, void* pObject)
{
    pSelf->nValue = sub_0000000140A3D030(pObject);
    pSelf->pObject = pObject;
    return pSelf;
}
