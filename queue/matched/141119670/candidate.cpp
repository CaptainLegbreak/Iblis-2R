union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

struct CallObject_141119670
{
    virtual void Destroy(int);
};

// A callable kept in place, or (bit 0 set) a pointer to one kept elsewhere; 1 alone means empty.
struct Callable_141119670
{
    Tagged14005F1C0 tag;
    char inlineStorage[32];

    CallObject_141119670* Get()
    {
        if (tag.bHeap)
            return (CallObject_141119670*)(tag.nValue & ~1ull);
        return (CallObject_141119670*)this;
    }
    void Reset()
    {
        auto object = Get();
        if (object)
        {
            object->Destroy(0);
            sub_000000014005F1C0(&tag);
        }
    }
    Callable_141119670(Callable_141119670&& tOther)
    {
        tag.nValue = 1;
        sub_000000014008F8C0(&tag.nValue, &tOther.tag.nValue);
    }
    Callable_141119670& operator=(Callable_141119670&& tOther)
    {
        Reset();
        sub_000000014008F8C0(&tag.nValue, &tOther.tag.nValue);
        return *this;
    }
    ~Callable_141119670()
    {
        Reset();
    }
};

template <typename T>
struct Optional_141119670
{
    T tValue;
    bool bHasValue;

    Optional_141119670(const Optional_141119670& tOther)
    {
        bHasValue = tOther.bHasValue;
        if (bHasValue)
            tValue = tOther.tValue;
    }
    void Construct(const T& v)
    {
        tValue = v;
        bHasValue = true;
    }
    Optional_141119670& operator=(const Optional_141119670& tOther)
    {
        T v;
        if (tOther.bHasValue)
            v = tOther.tValue;
        if (tOther.bHasValue && bHasValue)
            tValue = v;
        else if (tOther.bHasValue)
            Construct(v);
        else if (bHasValue)
            bHasValue = false;
        return *this;
    }
};

struct Task_141119670
{
    Optional_141119670<unsigned long long> tWhen;   // 0x00
    Callable_141119670 tCallback;                   // 0x10
    unsigned long long nId;                         // 0x38

    Task_141119670(Task_141119670&& tOther)
        : tWhen(tOther.tWhen), tCallback(static_cast<Callable_141119670&&>(tOther.tCallback)), nId(tOther.nId)
    {
    }
    Task_141119670& operator=(Task_141119670&& tOther);   // 0x0000000141113170
};

// Swaps two tasks.
// 0x0000000141119670
void sub_0000000141119670(Task_141119670& tLeft, Task_141119670& tRight)
{
    Task_141119670 tTemp(static_cast<Task_141119670&&>(tLeft));
    tLeft = static_cast<Task_141119670&&>(tRight);
    tRight.tWhen = tTemp.tWhen;
    tRight.tCallback = static_cast<Callable_141119670&&>(tTemp.tCallback);
    tRight.nId = tTemp.nId;
}
