extern bool g_0000000141DEBDE1;   // 0x0000000141DEBDE1
extern unsigned char g_0000000141C78ABF;   // 0x0000000141C78ABF
void sub_00000001400CC560(unsigned char nSource, int nCode, int nFlags);   // 0x00000001400CC560

struct Object_00000001400CFE60 { char pad0[0xC]; int nCount; };

// 0x00000001400CFE60
bool sub_00000001400CFE60(Object_00000001400CFE60* pObject)
{
    if (pObject && pObject->nCount && !g_0000000141DEBDE1)
    {
        g_0000000141DEBDE1 = true;
        sub_00000001400CC560(g_0000000141C78ABF, 0xD3, 1);
    }
    return true;
}
