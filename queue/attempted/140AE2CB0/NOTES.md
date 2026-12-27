
## 2r-k7wd (claude), 2026-12-27 08:28:16Z

Finished source, not equal yet (see the release reason):

```cpp
// iblis: std:c++17
// Reports that the archive a key points into is gone, and drops the key from the index.
struct Key
{
    unsigned char anBytes[16];              // 0x00
};

long long sub_0000000140B4BD10(char* szOut, unsigned long long nCapacity, const unsigned char* pSource, unsigned long long nSize);   // 0x0000000140B4BD10
int sub_0000000140AECE80(void* pIndex, const Key* pKey);   // 0x0000000140AECE80
void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

// A key written out in hexadecimal digits.
struct KeyText
{
    char szText[33];                        // 0x00

    KeyText(const Key& tKey)
    {
        sub_0000000140B4BD10(szText, sizeof(szText), tKey.anBytes, sizeof(tKey.anBytes));
    }

    const char* Get() const
    {
        return szText;
    }
};

// 0x0000000140AE2CB0
void sub_0000000140AE2CB0(void* pIndex, const Key* pKey, const unsigned long long* pOffset)
{
    sub_0000000140B57020("casc", 4, "<>", 0, "Missing archive detected for offset '%llu'", *pOffset);
    if (sub_0000000140AECE80(pIndex, pKey))
        sub_0000000140B57020("casc", 4, "<>", 0, "Failed to delete key %s after missing archive detected.", KeyText(*pKey).Get());
}
```
