struct Texture_140A37FB0;
struct CopyRegion_140A37FB0;
struct Context_140A37FB0
{
    void CopyTexture(Texture_140A37FB0* pFrom, Texture_140A37FB0* pTo, const CopyRegion_140A37FB0& tRegion);   // 0x0000000140A37FB0
};

// 0x0000000140A2E0B0
void sub_0000000140A2E0B0(char* pThis, void* p2, void* p3, void* p4)
{
    ((Context_140A37FB0*)(pThis - 0x20))->CopyTexture((Texture_140A37FB0*)p2, (Texture_140A37FB0*)p3, *(const CopyRegion_140A37FB0*)p4);
}
