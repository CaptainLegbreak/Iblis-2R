struct Channel_0000000140137FD0
{
    bool bActive;                           // 0x00
    char pad0x01[0x07];
    unsigned int nUser;                     // 0x08: below 4 for an XInput pad
    char pad0x0C[0x04];
    long long nDeviceId;                    // 0x10
};
extern Channel_0000000140137FD0 g_0000000141C2D670[8];   // 0x0000000141C2D670
struct Vibration_140B3FF50
{
    unsigned short nLeft;                   // 0x00
    unsigned short nRight;                  // 0x02
};
extern Vibration_140B3FF50 g_0000000141E81214;   // 0x0000000141E81214
typedef unsigned long (*SetState_140B3FF50)(unsigned long nUser, Vibration_140B3FF50* pVibration);
extern SetState_140B3FF50 g_000000014154F140;   // 0x000000014154F140

struct Small_140B3FF50
{
    unsigned char nLeft;                    // 0x00
    unsigned char nRight;                   // 0x01
};
struct Tree_140B469F0;
struct Value_140B46830;
Value_140B46830* sub_0000000140B46830(Tree_140B469F0*, const unsigned int* pKey);   // 0x0000000140B46830
struct Node_140B469F0;
extern Node_140B469F0* g_0000000141C2D538;   // 0x0000000141C2D538
long sub_1414AFB50_SetValues(int nId, const unsigned char* values);   // 0x00000001414AFB50

__forceinline int Take_140B3FF50(unsigned short nValue)
{
    int n = nValue;
    int& nTaken = n;
    return nTaken;
}
inline void SetOther_140B3FF50(unsigned int nUser, float fLeft, float fRight)
{
    unsigned short* pLast = (unsigned short*)sub_0000000140B46830((Tree_140B469F0*)&g_0000000141C2D538, &nUser);
    union
    {
        Small_140B3FF50 t;
        unsigned char a[2];
        unsigned short n;
    } tNew;
    tNew.t.nLeft = (unsigned char)(int)(fLeft * 255.0);
    tNew.t.nRight = (unsigned char)(int)(fRight * 255.0);
    const unsigned short nNew = Take_140B3FF50(tNew.n);
    if (nNew != *pLast)
    {
        sub_1414AFB50_SetValues(nUser, tNew.a);
        *pLast = tNew.n;
    }
}

// Sets a pad's two motors, 0 to 1: through XInput for the first four users, otherwise through the other pad library, and
// only when the values changed.
// 0x0000000140B3FF50
void sub_0000000140B3FF50(char nPad, float fLeft, float fRight)
{
    g_0000000141E81214.nLeft = (unsigned short)(int)(fLeft * 65535.0f);
    g_0000000141E81214.nRight = (unsigned short)(int)(fRight * 65535.0f);
    if (nPad < 0 || nPad >= 8)
        return;
    if (!g_0000000141C2D670[nPad].bActive)
        return;
    const unsigned int nIndex = g_0000000141C2D670[nPad].nUser;
    if (nIndex < 4)
    {
        g_000000014154F140(nIndex, &g_0000000141E81214);
        return;
    }
    SetOther_140B3FF50(nIndex, fLeft, fRight);
}
