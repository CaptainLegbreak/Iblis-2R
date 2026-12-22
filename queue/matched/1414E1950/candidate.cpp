#include <atomic>
#include <intrin.h>
#include <intrin.h>
struct Ref
{
    virtual void S0();
    virtual void S1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile uses, weaks;
};
struct TimeValue
{
    long long value;
    TimeValue(long long v)
        : value(v)
    {
    }
};
struct Item
{
    virtual void S0();
    virtual TimeValue Time();
};
struct Shared
{
    Item* object;
    Ref* ref;
    Item* operator->() const
    {
        return object;
    }
    ~Shared()
    {
        auto p = ref;
        if (p && (*(std::atomic<int>*)(&p->uses)).fetch_sub(1) == 1)
        {
            p->Destroy();
            if ((*(std::atomic<int>*)(&p->weaks)).fetch_sub(1) - 1 == 0)
                p->DeleteThis();
        }
    }
};
struct Provider
{
    virtual void S0();
    virtual void S1();
    virtual void S2();
    virtual void S3();
    virtual void S4();
    virtual Shared Get();
};
struct Owner
{
    char prefix[0x48];
    Provider* provider;
};
// Inferred nontrivial8B time value and actual16B strong temporary; destructor slots10/18 retained, no std shared_ptr identity asserted.
// 0x00000001414E1950
long long sub_00000001414E1950(Owner* self)
{
    return self->provider->Get()->Time().value / 1000000;
}
