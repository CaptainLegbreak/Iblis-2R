extern "C" int abs(int);
#pragma intrinsic(abs)
struct Vector_F08940{int values[3];int&operator[](unsigned long long index){return values[index];}};
Vector_F08940*sub_0000000140F08940(Vector_F08940*out,int from,int to,bool absolute); // 0x0000000140F08940

// The signs and the places of the second and third axis, for each pair of the first four orientations.
struct Sign_F08940{signed char x,y;};struct Permutation_F08940{unsigned char x,y;};
extern const Sign_F08940 g_00000001416CE898[16]; // 0x00000001416CE898
extern const Permutation_F08940 g_00000001416CE8B8[16]; // 0x00000001416CE8B8

inline int Take_140F08AE0(const Vector_F08940& t, int n)
{
    const int nValue = t.values[abs(n) - 1];
    return n < 0 ? -nValue : nValue;
}

// Turns a vector from one orientation of the axes into another; sizes keep their sign.
// 0x0000000140F08AE0
Vector_F08940* sub_0000000140F08AE0(Vector_F08940* pOut, int nFrom, int nTo, const Vector_F08940* pVector, bool bAbsolute)
{
    if (nFrom < 4 && nTo < 4)
    {
        const int nIndex = nFrom * 4 + nTo;
        if (bAbsolute)
        {
            const int z = pVector->values[g_00000001416CE8B8[nIndex].y];
            const int y = pVector->values[g_00000001416CE8B8[nIndex].x];
            pOut->values[0] = pVector->values[0];
            pOut->values[1] = y;
            pOut->values[2] = z;
        }
        else
        {
            const int z = g_00000001416CE898[nIndex].y * pVector->values[g_00000001416CE8B8[nIndex].y];
            const int y = g_00000001416CE898[nIndex].x * pVector->values[g_00000001416CE8B8[nIndex].x];
            pOut->values[0] = pVector->values[0];
            pOut->values[2] = z;
            pOut->values[1] = y;
        }
    }
    else
    {
        Vector_F08940 tMap;
        sub_0000000140F08940(&tMap, nFrom, nTo, bAbsolute);
        const int x = Take_140F08AE0(*pVector, tMap.values[0]);
        const int y = Take_140F08AE0(*pVector, tMap.values[1]);
        const int z = Take_140F08AE0(*pVector, tMap.values[2]);
        pOut->values[0] = x;
        pOut->values[1] = y;
        pOut->values[2] = z;
    }
    return pOut;
}
