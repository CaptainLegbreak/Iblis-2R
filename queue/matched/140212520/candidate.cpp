// Source by chat 2r-ij91 (Codex), released as a near miss; it matches since match.py learned more of what link-time code generation does.
#include "D2Assert.h"

struct ActRecord {
    int id;
    int firstLevel;
    unsigned char reserved[132];
};

struct D2DataTablesStrc {
    unsigned char reserved[256];
    ActRecord* acts;
    int actCount;
};

struct D2DataTablesSlotStrc {
    D2DataTablesStrc* pDataTables;
    void* pUnused;
};

extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x141D259C0

// 0x140212520
unsigned char DATATBLS_GetActFromLevel(unsigned char version, int level)
{
    D2_ASSERT(version >= 1 && version <= 3);
    D2DataTablesStrc* tables = g_aDataTables[version].pDataTables;
    for (int act = tables->actCount - 1; act >= 0; --act) {
        if (level >= tables->acts[act].firstLevel)
            return static_cast<unsigned char>(act);
    }
    return 0;
}
