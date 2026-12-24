struct Texture_1409C52C0;
struct CopyRegion_1409C52C0;
struct Context_1409C52C0
{
    void CopyTexture(Texture_1409C52C0* pFrom, Texture_1409C52C0* pTo, const CopyRegion_1409C52C0& tRegion);   // 0x00000001409C52C0
};

// 0x00000001409BB4A0
void sub_00000001409BB4A0(char* pThis, void* p2, void* p3, void* p4)
{
    ((Context_1409C52C0*)(pThis - 0x20))->CopyTexture((Texture_1409C52C0*)p2, (Texture_1409C52C0*)p3, *(const CopyRegion_1409C52C0*)p4);
}
