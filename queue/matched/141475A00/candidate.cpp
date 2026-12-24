// Adds a report's metrics: "<name>.count" with the count (kind 4), then the name with the second count (kind 4),
// two more counters (kinds 2 and 3) and, when it is not zero, the value (kind 1); each entry is a new element of the
// metric list with its name set.
struct Object_14148CCB0;
struct Field_1412B9170;
Object_14148CCB0* sub_00000001412B9170(Field_1412B9170* p);   // 0x00000001412B9170
struct Object_14148D950;
void sub_00000001412D5900(Object_14148D950* pThis, const char* pValue);   // 0x00000001412D5900
int sub_000000014005FAE0(void* pFirst, void* pSecond, const char* szFormat, ...);   // 0x000000014005FAE0

struct Metric_141475A00
{
    char unk00[0x30];
    unsigned int nHasBits;   // 0x30
    char unk34[0x48 - 0x34];
    double dValue;   // 0x48
    int nKind;   // 0x50

    void SetValue(double d)
    {
        nHasBits |= 0x4u;
        dValue = d;
    }
    void SetKind(int n)
    {
        nHasBits |= 0x8u;
        nKind = n;
    }
};

struct Stats_141475A00
{
    unsigned long long nCount;   // 0x00
    unsigned long long nTotal;   // 0x08
    unsigned long long nSecond;   // 0x10
    unsigned long long nThird;   // 0x18
    double dValue;   // 0x20
};

struct __declspec(align(16)) Key_141475A00
{
    char aText[0x40];
};

struct Text_141475A00
{
    char aText[0x40];
};

static __forceinline Text_141475A00 MakeKey(const char* szName)
{
    Text_141475A00 tText;
    sub_000000014005FAE0(tText.aText, (void*)0x40, "%s%s", szName, ".count");
    return tText;
}

struct Report_141475A00
{
    char unk00[0x38];
    char aMetrics[0x18];   // 0x38

    __forceinline Metric_141475A00* AddMetric(const char* szName)
    {
        Metric_141475A00* pMetric = (Metric_141475A00*)sub_00000001412B9170((Field_1412B9170*)aMetrics);
        sub_00000001412D5900((Object_14148D950*)pMetric, szName);
        return pMetric;
    }
    __forceinline void AddCount(const char* szName, unsigned long long nValue, int nKind)
    {
        if (nValue)
        {
            Metric_141475A00* pMetric = AddMetric(szName);
            pMetric->SetValue((double)nValue);
            pMetric->SetKind(nKind);
        }
    }

    void sub_0000000141475A00(const char* szName, const Stats_141475A00* pStats);
};

// 0x0000000141475A00
void Report_141475A00::sub_0000000141475A00(const char* szName, const Stats_141475A00* pStats)
{
    Key_141475A00 tKey;
    *(Text_141475A00*)tKey.aText = MakeKey(szName);
    AddCount(tKey.aText, pStats->nCount, 4);
    AddCount(szName, pStats->nTotal, 4);
    AddCount(szName, pStats->nSecond, 2);
    AddCount(szName, pStats->nThird, 3);
    double dValue = pStats->dValue;
    if (dValue != 0.0)
    {
        Metric_141475A00* pMetric = AddMetric(szName);
        pMetric->SetValue(dValue);
        pMetric->SetKind(1);
    }
}
