// Copies the 0x48-byte record at +8 and passes it, with a pointer to its second half, to slot 1 of the global sink.
struct Record_1405E3920
{
    int aFirst[9];                          // 0x00
    int aSecond[9];                         // 0x24
};

struct Unk141527CE0 { void (**pVtbl)(Unk141527CE0*, unsigned int); };
extern Unk141527CE0 g_0000000141EACBE0;   // 0x0000000141EACBE0
typedef void (*Submit_1405E3920)(Unk141527CE0* pSink, const Record_1405E3920* pRecord, const int* pSecond);

struct Object_1405E3920
{
    void* pVtbl;                            // 0x00
    Record_1405E3920 tRecord;               // 0x08
};

// 0x00000001405E3920
void sub_00000001405E3920(Object_1405E3920* pThis)
{
    Record_1405E3920 tRecord = pThis->tRecord;
    reinterpret_cast<Submit_1405E3920>(g_0000000141EACBE0.pVtbl[1])(&g_0000000141EACBE0, &tRecord, tRecord.aSecond);
}
