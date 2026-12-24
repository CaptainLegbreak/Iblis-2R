struct String_1400357E0;
struct String_1400357E0
{
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};

struct Text_140A15640
{
    char* pData;           // 0x00
    __int64 nSize;         // 0x08
};

struct Builder_140A15640
{
    char pad00[0x8];
    Text_140A15640 tText;  // 0x08
};

struct View_140A15640
{
    void* pData;           // 0x00
    __int64 nCount;        // 0x08
};

// Appends the text, separated from what is already there by "; ".
// 0x0000000140A15640
void sub_0000000140A15640(Builder_140A15640* pBuilder, void* p2, void* p3, const View_140A15640* pView)
{
    Text_140A15640* pText = &pBuilder->tText;
    if (pText->nSize)
        ((String_1400357E0*)pText)->append((const char*)((void*)"; "), 2);
    ((String_1400357E0*)pText)->append((const char*)pView->pData, pView->nCount);
}
