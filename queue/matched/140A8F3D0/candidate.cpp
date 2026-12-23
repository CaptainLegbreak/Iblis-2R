struct String_140035890;
String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005F130

struct Text_140A8F3D0
{
    char* pData;           // 0x00
    __int64 nSize;         // 0x08
};

struct Builder_140A8F3D0
{
    char pad00[0x8];
    Text_140A8F3D0 tText;  // 0x08
};

struct View_140A8F3D0
{
    void* pData;           // 0x00
    __int64 nCount;        // 0x08
};

// Appends the text, separated from what is already there by "; ".
// 0x0000000140A8F3D0
void sub_0000000140A8F3D0(Builder_140A8F3D0* pBuilder, void* p2, void* p3, const View_140A8F3D0* pView)
{
    Text_140A8F3D0* pText = &pBuilder->tText;
    if (pText->nSize)
        sub_000000014005F130((String_140035890*)pText, (const char*)((void*)"; "), 2);
    sub_000000014005F130((String_140035890*)pText, (const char*)pView->pData, pView->nCount);
}
