union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0*); // 0x000000014005EF70
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

struct CallObject_141094E80
{
    virtual void Destroy(int);
};

// A callable kept in place, or (bit 0 set) a pointer to one kept elsewhere; 1 alone means empty.
struct Callable_141094E80
{
    Tagged14005F1C0 tag;
    char inlineStorage[32];

    CallObject_141094E80* Get()
    {
        if (tag.bHeap)
            return (CallObject_141094E80*)(tag.nValue & ~1ull);
        return (CallObject_141094E80*)this;
    }
    void Reset()
    {
        auto object = Get();
        if (object)
        {
            object->Destroy(0);
            sub_000000014005EF70(&tag);
        }
    }
    Callable_141094E80(Callable_141094E80&& tOther)
    {
        tag.nValue = 1;
        sub_000000014007FF80(&tag.nValue, &tOther.tag.nValue);
    }
    Callable_141094E80& operator=(Callable_141094E80&& tOther)
    {
        Reset();
        sub_000000014007FF80(&tag.nValue, &tOther.tag.nValue);
        return *this;
    }
    ~Callable_141094E80()
    {
        Reset();
    }
};

template <typename T>
struct Optional_141094E80
{
    T tValue;
    bool bHasValue;

    Optional_141094E80(const Optional_141094E80& tOther)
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
    Optional_141094E80& operator=(const Optional_141094E80& tOther)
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

struct Task_141094E80
{
    Optional_141094E80<unsigned long long> tWhen;   // 0x00
    Callable_141094E80 tCallback;                   // 0x10
    unsigned long long nId;                         // 0x38

    Task_141094E80(Task_141094E80&& tOther)
        : tWhen(tOther.tWhen), tCallback(static_cast<Callable_141094E80&&>(tOther.tCallback)), nId(tOther.nId)
    {
    }
    Task_141094E80& operator=(Task_141094E80&& tOther);   // 0x000000014108EDA0
};

// Swaps two tasks.
// 0x0000000141094E80
void sub_0000000141094E80(Task_141094E80& tLeft, Task_141094E80& tRight)
{
    Task_141094E80 tTemp(static_cast<Task_141094E80&&>(tLeft));
    tLeft = static_cast<Task_141094E80&&>(tRight);
    tRight.tWhen = tTemp.tWhen;
    tRight.tCallback = static_cast<Callable_141094E80&&>(tTemp.tCallback);
    tRight.nId = tTemp.nId;
}
