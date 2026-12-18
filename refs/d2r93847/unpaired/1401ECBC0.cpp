// 0x00000001401ECBC0  client waypoint panel: allocates the panel's waypoint record and loads every ActInfo row
// mxl2012-d2r: "client waypoint panel: loads actinfo rows into 0x34-byte entries (vector 0x2a96a28)".
// The per-row loader 0x1401E94E0 is the call operator of a captureless lambda kept out of line (its object sits in
// rcx's home slot); it is declared here as an explicit functor (non-original form).
// iblis: std:c++17

struct D2WaypointDataStrc;

struct D2ActInfoTxt
{
    char _unk0x00[0x8C];
};

struct D2DataTables
{
    char _unk0x00[0x100];
    D2ActInfoTxt* pActInfo;                          // +0x100
    unsigned long long nActInfo;                     // +0x108
};

struct D2ClientGlobalsStrc
{
    char _unk0x00[0x9CF];
    unsigned char nDataFlag;                         // +0x9CF
};

struct D2WaypointPanelRowLoader
{
    void operator()(const D2ActInfoTxt& tRow) const;   // 0x00000001401E94E0
};

D2ClientGlobalsStrc* sub_0000000140076010_GetClientGlobals();   // 0x0000000140076010
D2WaypointDataStrc* sub_00000001403D6710();   // 0x00000001403D6710
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
extern D2WaypointDataStrc* g_0000000142A969C8;   // 0x0000000142A969C8

// 0x00000001401ECBC0
void sub_00000001401ECBC0()
{
    const unsigned char nDataFlag = sub_0000000140076010_GetClientGlobals()->nDataFlag;
    g_0000000142A969C8 = sub_00000001403D6710();

    D2WaypointPanelRowLoader tLoader;
    D2DataTables* pDataTables = DATATBLS_GetDataTables(nDataFlag);
    const D2ActInfoTxt* pEnd = pDataTables->pActInfo + pDataTables->nActInfo;
    for (const D2ActInfoTxt* pRow = pDataTables->pActInfo; pRow != pEnd; ++pRow)
    {
        tLoader(*pRow);
    }
}
