struct Channel_00000001401643F0
{
    bool bActive;                           // 0x00
    char pad0x01[0x07];
    unsigned int nUser;                     // 0x08: below 4 for an XInput pad
    char pad0x0C[0x04];
    long long nDeviceId;                    // 0x10
};
extern Channel_00000001401643F0 g_0000000141D1C820[8];   // 0x0000000141D1C820
struct Vibration_140BBA000
{
    unsigned short nLeft;                   // 0x00
    unsigned short nRight;                  // 0x02
};
extern Vibration_140BBA000 g_0000000141F704BC;   // 0x0000000141F704BC
typedef unsigned long (*SetState_140BBA000)(unsigned long nUser, Vibration_140BBA000* pVibration);
extern SetState_140BBA000 g_00000001415DD140;   // 0x00000001415DD140

struct Small_140BBA000
{
    unsigned char nLeft;                    // 0x00
    unsigned char nRight;                   // 0x01
};
struct Tree_140BC0D30;
struct Value_140BC0B70;
Value_140BC0B70* sub_0000000140BC0B70(Tree_140BC0D30*, const unsigned int* pKey);   // 0x0000000140BC0B70
struct Node_140BC0D30;
extern Node_140BC0D30* g_0000000141D1CA10;   // 0x0000000141D1CA10
// iblis: differs the tree's own unit reads only its first field, the root pointer; here the whole tree is passed
long sub_14153E190_SetValues(int nId, const unsigned char* values);   // 0x000000014153E190

__forceinline int Take_140BBA000(unsigned short nValue)
{
    int n = nValue;
    int& nTaken = n;
    return nTaken;
}
inline void SetOther_140BBA000(unsigned int nUser, float fLeft, float fRight)
{
    unsigned short* pLast = (unsigned short*)sub_0000000140BC0B70((Tree_140BC0D30*)&g_0000000141D1CA10, &nUser);
    union
    {
        Small_140BBA000 t;
        unsigned char a[2];
        unsigned short n;
    } tNew;
    tNew.t.nLeft = (unsigned char)(int)(fLeft * 255.0);
    tNew.t.nRight = (unsigned char)(int)(fRight * 255.0);
    const unsigned short nNew = Take_140BBA000(tNew.n);
    if (nNew != *pLast)
    {
        sub_14153E190_SetValues(nUser, tNew.a);
        *pLast = tNew.n;
    }
}

// Sets a pad's two motors, 0 to 1: through XInput for the first four users, otherwise through the other pad library, and
// only when the values changed.
// 0x0000000140BBA000
void sub_0000000140BBA000(char nPad, float fLeft, float fRight)
{
    g_0000000141F704BC.nLeft = (unsigned short)(int)(fLeft * 65535.0f);
    g_0000000141F704BC.nRight = (unsigned short)(int)(fRight * 65535.0f);
    if (nPad < 0 || nPad >= 8)
        return;
    if (!g_0000000141D1C820[nPad].bActive)
        return;
    const unsigned int nIndex = g_0000000141D1C820[nPad].nUser;
    if (nIndex < 4)
    {
        g_00000001415DD140(nIndex, &g_0000000141F704BC);
        return;
    }
    SetOther_140BBA000(nIndex, fLeft, fRight);
}
