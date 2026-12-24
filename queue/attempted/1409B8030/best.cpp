struct Out_1409B8030 { char pad[0xA]; char bFlag; };
struct Src_1409B8030 { char pad[0x10]; char aKey[0xC]; char bFlag; };
void sub_00000001409ABD40(char* pKey, Out_1409B8030* pOut); // 0x00000001409ABD40

// 0x00000001409B8030
void sub_00000001409B8030(void* pUnused, Src_1409B8030* pSrc, Out_1409B8030* pOut)
{
    sub_00000001409ABD40(pSrc->aKey, pOut);
    pOut->bFlag = pSrc->bFlag;
}
