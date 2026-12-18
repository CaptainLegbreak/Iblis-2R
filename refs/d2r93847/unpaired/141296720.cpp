// Reads two values (0x140CEA9C0, 0x140CEAA00); when the first rose above the stored one while the two stored
// values were equal, calls 0x140CF8850(1.0f). Stores both and returns whether they are equal.

float sub_0000000140CEA9C0();   // 0x0000000140CEA9C0
float sub_0000000140CEAA00();   // 0x0000000140CEAA00
void sub_0000000140CF8850(float fValue);   // 0x0000000140CF8850

// 0x0000000141296720
bool sub_0000000141296720(float* pFirst, float* pSecond)
{
    const float fFirst = sub_0000000140CEA9C0();
    const float fSecond = sub_0000000140CEAA00();
    if (fFirst > *pFirst && *pSecond == *pFirst)
    {
        sub_0000000140CF8850(1.0f);
    }
    *pFirst = fFirst;
    *pSecond = fSecond;
    return fSecond == fFirst;
}
