// Adds a report's metrics: "<name>.count" with the count (kind 4), then the name with the second count (kind 4),
// two more counters (kinds 2 and 3) and, when it is not zero, the value (kind 1); each entry is a new element of the
// metric list with its name set.
struct Object_14151B2F0;
struct Field_14133FC30;
Object_14151B2F0* sub_000000014133FC30(Field_14133FC30* p);   // 0x000000014133FC30
struct Message_14136DF90;
void sub_000000014136DF90(Message_14136DF90* pMessage, const char* szKey);   // 0x000000014136DF90
int sub_00000001400649E0(void* pFirst, void* pSecond, const char* szFormat, ...);   // 0x00000001400649E0

struct Metric_141504040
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

struct Stats_141504040
{
    unsigned long long nCount;   // 0x00
    unsigned long long nTotal;   // 0x08
    unsigned long long nSecond;   // 0x10
    unsigned long long nThird;   // 0x18
    double dValue;   // 0x20
};

struct __declspec(align(16)) Key_141504040
{
    char aText[0x40];
};

struct Text_141504040
{
    char aText[0x40];
};

static __forceinline Text_141504040 MakeKey(const char* szName)
{
    Text_141504040 tText;
    sub_00000001400649E0(tText.aText, (void*)0x40, "%s%s", szName, ".count");
    return tText;
}

struct Report_141504040
{
    char unk00[0x38];
    char aMetrics[0x18];   // 0x38

    __forceinline Metric_141504040* AddMetric(const char* szName)
    {
        Metric_141504040* pMetric = (Metric_141504040*)sub_000000014133FC30((Field_14133FC30*)aMetrics);
        sub_000000014136DF90((Message_14136DF90*)pMetric, szName);
        return pMetric;
    }
    __forceinline void AddCount(const char* szName, unsigned long long nValue, int nKind)
    {
        if (nValue)
        {
            Metric_141504040* pMetric = AddMetric(szName);
            pMetric->SetValue((double)nValue);
            pMetric->SetKind(nKind);
        }
    }

    void sub_0000000141504040(const char* szName, const Stats_141504040* pStats);
};

// 0x0000000141504040
void Report_141504040::sub_0000000141504040(const char* szName, const Stats_141504040* pStats)
{
    Key_141504040 tKey;
    *(Text_141504040*)tKey.aText = MakeKey(szName);
    AddCount(tKey.aText, pStats->nCount, 4);
    AddCount(szName, pStats->nTotal, 4);
    AddCount(szName, pStats->nSecond, 2);
    AddCount(szName, pStats->nThird, 3);
    double dValue = pStats->dValue;
    if (dValue != 0.0)
    {
        Metric_141504040* pMetric = AddMetric(szName);
        pMetric->SetValue(dValue);
        pMetric->SetKind(1);
    }
}
