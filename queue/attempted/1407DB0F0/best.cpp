// Collects one shader of a shader file: its kind, its code and the code's size.
struct Chunk_14090C900
{
    unsigned int nTag;                      // 0x00
    unsigned char nKind;                    // 0x04
    char unk0x05[7];
    int nIndex;                             // 0x0C
    unsigned int nTable;                    // 0x10
    unsigned int nBegin;                    // 0x14
    unsigned int nEnd;                      // 0x18
};

// How a chunk keeps what is in it.
enum EChunkLayout
{
    CHUNK_EMPTY,
    CHUNK_NONE,
    CHUNK_CHILD,
    CHUNK_DATA,
    CHUNK_CHILD_TABLE,
    CHUNK_DATA_TABLE
};

// A reader's place in the file: the chunk it stands on, or none.
struct Reader_14090C900
{
    const Chunk_14090C900* pChunk;          // 0x00

    Reader_14090C900 Find(unsigned int nTag) const;   // 0x000000014090C900

    EChunkLayout GetLayout() const
    {
        if (!pChunk || pChunk->nEnd == pChunk->nBegin)
            return CHUNK_EMPTY;
        if (pChunk->nIndex == -1)
            return pChunk->nTable != pChunk->nBegin ? CHUNK_DATA_TABLE : CHUNK_DATA;
        return pChunk->nTable != pChunk->nBegin ? CHUNK_CHILD_TABLE : CHUNK_CHILD;
    }

    Reader_14090C900 GetAt(unsigned int nAt) const
    {
        switch (GetLayout())
        {
        case CHUNK_DATA_TABLE:
        {
            const unsigned int* const pTable = reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(pChunk) + pChunk->nTable);
            return Reader_14090C900{ reinterpret_cast<const Chunk_14090C900*>(reinterpret_cast<const char*>(pChunk) + (pTable[nAt] + pChunk->nBegin)) };
        }
        case CHUNK_EMPTY:
            return Reader_14090C900{ nullptr };
        case CHUNK_NONE:
            return Reader_14090C900{ nullptr };
        case CHUNK_CHILD:
        case CHUNK_DATA:
        case CHUNK_CHILD_TABLE:
            break;
        default:
            __assume(0);
        }
        return Reader_14090C900{ nullptr };
    }

    const char* GetData() const { return reinterpret_cast<const char*>(pChunk) + pChunk->nBegin; }
    unsigned int GetSize() const { return pChunk->nEnd - pChunk->nBegin; }
};

struct Shader_1407DB0F0
{
    unsigned char nKind;                    // 0x00
    unsigned char nGroup;                   // 0x01
    const char* pData;                      // 0x08
    unsigned int nSize;                     // 0x10
    char unk0x14[0x14];
};

struct Collector_1407DB0F0
{
    char unk0x00[0x18];
    Shader_1407DB0F0** ppShaders;           // 0x18
    unsigned int* pnShaders;                // 0x20
    const unsigned char* pnGroup;           // 0x28
    const unsigned int* pnAt;               // 0x30

    void Visit(Reader_14090C900 tShader);
};

__forceinline void Collector_1407DB0F0::Visit(Reader_14090C900 tShader)
{
    const Chunk_14090C900* const pShader = tShader.pChunk;
    if (pShader->nTag != 0x444D4853)
        return;
    const Reader_14090C900 tCode = tShader.Find(0x5B4D5250);
    const unsigned char nKind = pShader->nKind;
    Shader_1407DB0F0& tOut = (*ppShaders)[(*pnShaders)++];
    tOut.nKind = nKind;
    tOut.nGroup = *pnGroup;
    tOut.pData = tCode.GetAt(*pnAt).GetData();
    tOut.nSize = tCode.GetAt(*pnAt).GetSize();
}

// 0x00000001407DB0F0
void sub_00000001407DB0F0(Collector_1407DB0F0* pCollector, const Reader_14090C900& tShader)
{
    pCollector->Visit(tShader);
}
