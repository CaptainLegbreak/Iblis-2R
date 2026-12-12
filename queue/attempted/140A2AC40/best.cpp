struct Out_140A2AC40 { char pad[0xA]; char bFlag; };
struct Src_140A2AC40 { char pad[0x10]; char aKey[0xC]; char bFlag; };
void sub_0000000140A1E950(char* pKey, Out_140A2AC40* pOut); // 0x0000000140A1E950

// 0x0000000140A2AC40
void sub_0000000140A2AC40(void* pUnused, Src_140A2AC40* pSrc, Out_140A2AC40* pOut)
{
    sub_0000000140A1E950(pSrc->aKey, pOut);
    pOut->bFlag = pSrc->bFlag;
}
