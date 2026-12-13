// Copies the 0x48-byte record at +8 and passes it, with a pointer to its second half, to slot 1 of the global sink.
struct Record_1406531F0
{
    int aFirst[9];                          // 0x00
    int aSecond[9];                         // 0x24
};

struct Unk1415B6460 { void (**pVtbl)(Unk1415B6460*, unsigned int); };
extern Unk1415B6460 g_0000000141F9BFF0;   // 0x0000000141F9BFF0
typedef void (*Submit_1406531F0)(Unk1415B6460* pSink, const Record_1406531F0* pRecord, const int* pSecond);

struct Object_1406531F0
{
    void* pVtbl;                            // 0x00
    Record_1406531F0 tRecord;               // 0x08
};

// 0x00000001406531F0
void sub_00000001406531F0(Object_1406531F0* pThis)
{
    Record_1406531F0 tRecord = pThis->tRecord;
    reinterpret_cast<Submit_1406531F0>(g_0000000141F9BFF0.pVtbl[1])(&g_0000000141F9BFF0, &tRecord, tRecord.aSecond);
}
