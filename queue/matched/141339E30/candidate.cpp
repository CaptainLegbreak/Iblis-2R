extern void* g_00000001417F90F0[];   // 0x00000001417F90F0

struct Value_0000000141339E30
{
    const void* pType;
    void* pData;
    void* aStorage[4];
    Value_0000000141339E30() : pType((const void*)1) {}
};

typedef void (*Write_0000000141339E30)(void* pSink, Value_0000000141339E30* pValue, void* pThird, void* pFourth, void* pFifth);

struct SinkTable_0000000141339E30
{
    void* pSlot0;
    Write_0000000141339E30 pfnWrite;
};

struct Sink_0000000141339E30
{
    SinkTable_0000000141339E30* pTable;
};

// 0x0000000141339E30
void sub_0000000141339E30(Sink_0000000141339E30* pSink, void* pData, void* pThird, void* pFourth, void* pFifth)
{
    SinkTable_0000000141339E30* pTable = pSink->pTable;
    Value_0000000141339E30 value;
    Write_0000000141339E30 pfnWrite = pTable->pfnWrite;
    if (pData)
    {
        value.pData = pData;
        value.pType = (const char*)g_00000001417F90F0;
    }
    pfnWrite(pSink, &value, pThird, pFourth, pFifth);
}
