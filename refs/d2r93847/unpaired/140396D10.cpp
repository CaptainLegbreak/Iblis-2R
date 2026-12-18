// 0x0000000140396D10  D2Common\src\DataTbls\MonsterTbls.cpp
// D2R-only: looks a key up in the data tables' linker at +0x1440 (0x140A12420); 0 while the linker is missing.
// Written from the disassembly.

struct D2DataTables
{
    unsigned char pad0000[0x1440];
    void* pLinker1440;                                 // +0x1440
};

D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90
int sub_0000000140A12420(void* pLinker, int nKey, int nArg);   // 0x0000000140A12420

// 0x0000000140396D10
int sub_0000000140396D10(unsigned char nDataSet, int nKey)
{
    void* pLinker = DATATBLS_GetDataTables(nDataSet)->pLinker1440;
    if (!pLinker)
        return 0;

    return sub_0000000140A12420(pLinker, nKey, 0);
}
