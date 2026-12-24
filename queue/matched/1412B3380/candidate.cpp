extern void* g_000000014170BB08[];   // 0x000000014170BB08

struct Value_00000001412B3380
{
    const void* pType;
    void* pData;
    void* aStorage[4];
    Value_00000001412B3380() : pType((const void*)1) {}
};

typedef void (*Write_00000001412B3380)(void* pSink, Value_00000001412B3380* pValue, void* pThird, void* pFourth, void* pFifth);

struct SinkTable_00000001412B3380
{
    void* pSlot0;
    Write_00000001412B3380 pfnWrite;
};

struct Sink_00000001412B3380
{
    SinkTable_00000001412B3380* pTable;
};

// 0x00000001412B3380
void sub_00000001412B3380(Sink_00000001412B3380* pSink, void* pData, void* pThird, void* pFourth, void* pFifth)
{
    SinkTable_00000001412B3380* pTable = pSink->pTable;
    Value_00000001412B3380 value;
    Write_00000001412B3380 pfnWrite = pTable->pfnWrite;
    if (pData)
    {
        value.pData = pData;
        value.pType = (const char*)g_000000014170BB08;
    }
    pfnWrite(pSink, &value, pThird, pFourth, pFifth);
}
