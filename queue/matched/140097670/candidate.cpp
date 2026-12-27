// Runs when the value of a console variable changes: keeps the new value, sets a second variable to on or off by it
// and refreshes the saved unit reference.

struct CVar_14075DB60;
struct Loader_140580780;
struct UNIT;

extern int g_0000000141D27644;                          // 0x0000000141D27644
extern void* g_0000000141D26BB8;              // 0x0000000141D26BB8
extern Loader_140580780 g_0000000141D26BC0;             // 0x0000000141D26BC0

void sub_000000014075DB60(CVar_14075DB60* pVar, int nValue);   // 0x000000014075DB60
UNIT* sub_00000001405827B0(UNIT* pUnit);                       // 0x00000001405827B0

// 0x0000000140097670
void sub_0000000140097670(void* pVar, const int* pValue)
{
    const int nValue = *pValue;
    g_0000000141D27644 = nValue;
    switch (nValue)
    {
    case 0:
        sub_000000014075DB60((CVar_14075DB60*)g_0000000141D26BB8, 0);
        break;
    case 1:
    case 2:
    default:
        sub_000000014075DB60((CVar_14075DB60*)g_0000000141D26BB8, 1);
        break;
    }
    sub_00000001405827B0((UNIT*)&g_0000000141D26BC0);
}
