union _LARGE_INTEGER { long long QuadPart; };
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(_LARGE_INTEGER* lpPerformanceCount);

typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38

struct in_place_t {};

struct OptionalTime
{
    unsigned long long value;
    bool has_value;

    OptionalTime(in_place_t, unsigned long long v) : value(v), has_value(true) {}
    OptionalTime(unsigned long long v) : OptionalTime(in_place_t(), v) {}

    OptionalTime& operator=(const OptionalTime& other)
    {
        if (has_value)
        {
            if (other.has_value)
                value = other.value;
            else
                has_value = false;
        }
        else if (other.has_value)
        {
            value = other.value;
            has_value = true;
        }
        return *this;
    }
};

struct DelayWidget {
    unsigned char pad[136];
    unsigned long start;
    unsigned long elapsed;
    bool enabled;
    bool timed;
    OptionalTime timestamp;
    unsigned char gap[80];
    int duration;
};

void sub_00000001406C4D20(DelayWidget* widget);   // 0x00000001406C4D20

inline unsigned long long GetNanoseconds_1406C4D80()
{
    _LARGE_INTEGER li;
    QueryPerformanceCounter(&li);
    unsigned long long nCount = li.QuadPart;
    unsigned long long nFrequency = g_0000000141D1CA38();
    unsigned long long nWhole = nCount / nFrequency;
    unsigned long long nPart = nCount % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}

// 0x00000001406C4D80
void sub_00000001406C4D80(DelayWidget* widget)
{
    if (widget->timed && widget->duration > 0)
    {
        if (!widget->timestamp.has_value)
        {
            widget->timestamp = GetNanoseconds_1406C4D80();
        }
    }
    else
    {
        sub_00000001406C4D20(widget);
    }
}
