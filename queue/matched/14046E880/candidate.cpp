struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(unsigned char,int); // 0x0000000140067390

struct Game_14046E880
{
    char unk000[0x1BD];
    unsigned char nVersion;                 // 0x1BD
};

struct Context_14046E880
{
    char unk00[0x14];
    unsigned char nFlags;                   // 0x14
};

struct Record_14046E880
{
    char unk00[0x27];
    unsigned char nFlags;                   // 0x27
};

// A 40-byte entry: a record id, a kind and a flag that skips the record lookup.
struct Entry_14046E880
{
    char unk00[0x14];
    int nId;                                // 0x14
    char unk18[0x0C];
    unsigned char nKind;                    // 0x24
    unsigned char bNoRecord;                // 0x25
    char unk26[0x02];
};

struct EntryArray_14046E880
{
    Entry_14046E880* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
};

// Combines the flags of every entry: 8 when its record is marked, plus a flag for its kind (an unknown kind
// contributes nothing at all).
// 0x000000014046E880
unsigned int sub_000000014046E880(Game_14046E880* pGame, Context_14046E880* pContext, EntryArray_14046E880* pEntries)
{
    unsigned int nResult = 0;
    for (Entry_14046E880* pEntry = pEntries->pData, *pEnd = pEntry + pEntries->nSize; pEntry != pEnd; ++pEntry)
    {
        unsigned char nVersion = !pGame ? 0 : pGame->nVersion;
        unsigned int nFlags = 0;
        if (!pEntry->bNoRecord)
        {
            Record_14046E880* pRecord = (Record_14046E880*)sub_0000000140067390(nVersion, pEntry->nId);
            if (pRecord && (pRecord->nFlags & 1))
                nFlags = 8;
        }
        switch (pEntry->nKind)
        {
        case 4:
        case 12:
            nFlags |= 1;
            break;
        case 5:
            nFlags |= 2;
            break;
        case 7:
            nFlags |= 0x10;
            break;
        case 3:
        case 11:
            nFlags |= 4;
            break;
        case 13:
            nFlags |= 0x11;
            break;
        case 2:
            if (pContext->nFlags & 2)
                nFlags |= 0x20;
            break;
        default:
            nFlags = 0;
            break;
        }
        nResult |= nFlags;
    }
    return nResult;
}
