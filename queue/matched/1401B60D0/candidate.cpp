#include "D2Assert.h"
struct D2UnitStrc{char pad[0x1BD];unsigned char version;};
struct Record_1401B7560{char a[0x24];unsigned flags;char b[0x4C];short stat;char d[0x2A];short state;char e[0xC0];short overlay,sound;};
struct Record_1400DD5D0;struct StatRecord;struct StatList;struct Entry_14020EC20;struct Unit_14020EC20;struct Object_1401B5340;
Record_1401B7560*sub_0000000140067390(unsigned char,int); // 0x0000000140067390
Record_1400DD5D0*sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
int BaseStat(StatList*,int,StatRecord*); // 0x000000014020BB00
Entry_14020EC20*sub_000000014020EC20(Unit_14020EC20*,int); // 0x000000014020EC20
int sub_000000014028D240(unsigned char,Object_1401B5340*,int,int,int); // 0x000000014028D240
struct Tables{char a[0x298];int states;char b[0xFC4];int stats;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
inline unsigned char Version(D2UnitStrc*u){if(!u)return 0;return u->version;}
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
inline int Value(unsigned char v,Entry_14020EC20*l,int stat){auto r=sub_00000001400DD5D0(v,stat);if(!r)return 0;return BaseStat(reinterpret_cast<StatList*>(l),int(unsigned(stat)<<16),reinterpret_cast<StatRecord*>(r));}
#define MIN(a,b) ((a)<(b)?(a):(b))
#define MAX(a,b) ((a)>(b)?(a):(b))
void sub_00000001400CAD10(void*,int,int,int,int,int,int); // 0x1400CAD10
void sub_00000001400F0180(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180
// How many charges the state holds, from one to three.
inline int Charges(unsigned char v,Entry_14020EC20*l,int stat){int n=Value(v,l,stat);return MIN(MAX(n,1),3);}
// Shows the skill's overlay and plays its sound; a skill that charges up has one of each for every charge.
// iblis: differs same actual Unit prefix as canonical D2UnitStrc.
// 0x00000001401B60D0
int sub_00000001401B60D0(D2UnitStrc* u, int id)
{
    auto v = Version(u);
    auto row = sub_0000000140067390(v, id);
    if (!row)
        return 0;
    int nOverlay = 0;
    int nSound = 0;
    if (!(row->flags & 4))
    {
        nOverlay = row->overlay;
        nSound = row->sound;
    }
    else
    {
        Entry_14020EC20* list = nullptr;
        if (row->state >= 0 && row->state < GetTables(v)->states && row->stat >= 0 && row->stat < GetTables(v)->stats)
            list = sub_000000014020EC20(reinterpret_cast<Unit_14020EC20*>(u), row->state);
        if (list)
        {
            int n = Value(v, list, row->stat);
            n = MIN(MAX(n, 1), 3);
            nOverlay = row->overlay - 1 + n;
            nSound = row->sound + n - 1;
        }
        else
        {
            nOverlay = row->overlay;
            nSound = row->sound;
        }
    }
    sub_00000001400CAD10(u, nOverlay, 2, 0, 0, 0, 0);
    sub_00000001400F0180(nSound, u, nullptr, nullptr, false);
    return 1;
}
