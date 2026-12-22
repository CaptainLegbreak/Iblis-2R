#include "D2R/Allocator.h"

struct ListNode;
void sub_000000014023A3B0(ListNode* pNode);   // 0x000000014023A3B0
struct Object239750;
void sub_0000000140239750(Object239750* self);   // 0x0000000140239750
struct Table_140239AE0;
void sub_0000000140239AE0(Table_140239AE0* pThis);   // 0x0000000140239AE0

struct Bucket_140238630
{
    void* unk0x00[2];
    unsigned long long nFirst;              // 0x10: the first node; bit 0 is set at the end of the chain
};
// A hash map whose nodes also hang in one list.
struct __declspec(novtable) Map_140238630
{
    virtual void Remove(void* pNode);
    char tList[0x18];                       // 0x08
    int nCount;                             // 0x20
    int unk0x24;
    unsigned int nBuckets;                  // 0x28
    Bucket_140238630* pBuckets;             // 0x30
    char unk0x38[0x10];

    __forceinline void Clear()
    {
        nCount = 0;
        sub_000000014023A3B0((ListNode*)tList);
        unsigned int i = 0;
        if (i < nBuckets)
        {
            for (;;)
            {
                unsigned long long nNode = pBuckets[i].nFirst;
                if ((nNode & 1) || !nNode)
                {
                    if (++i >= nBuckets)
                        break;
                }
                else
                {
                    Remove((void*)nNode);
                }
            }
        }
    }
};
struct __declspec(novtable) MapA_140238630 : Map_140238630
{
    __forceinline ~MapA_140238630() { sub_0000000140239AE0((Table_140239AE0*)this); }
};
struct __declspec(novtable) MapB_140238630 : Map_140238630
{
    __forceinline ~MapB_140238630()
    {
        Clear();
        sub_0000000140239750((Object239750*)this);
    }
};

struct Base_140238630
{
    virtual void Vf0() = 0;
    virtual void Vf1() = 0;
    virtual void Vf2() = 0;
    virtual void Vf3() = 0;
    virtual void Vf4() = 0;
    virtual void Vf5() = 0;
    virtual void Vf6() = 0;
    virtual void Vf7() = 0;
    virtual void Vf8() = 0;
    virtual void Vf9() = 0;
    virtual void Vf10() = 0;
    virtual ~Base_140238630() {}
};
struct Object_140238630 : Base_140238630
{
    MapA_140238630 t008;                    // 0x08
    MapA_140238630 t050;                    // 0x50
    MapB_140238630 t098;                    // 0x98

    Object_140238630();
    void Vf0() override;   // 0x0000000140238790
    void Vf1() override;   // 0x00000001402388B0
    void Vf2() override;   // 0x0000000140238960
    void Vf3() override;   // 0x0000000140238B10
    void Vf4() override;   // 0x0000000140238C50
    void Vf5() override;   // 0x0000000140238CC0
    void Vf6() override;   // 0x0000000140238F50
    void Vf7() override;   // 0x0000000140238ED0
    void Vf8() override;   // 0x0000000140238770
    void Vf9() override;   // 0x0000000140238780
    void Vf10() override;   // 0x0000000140238E60
    ~Object_140238630() override { t008.Clear(); }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_140238630::Object_140238630() {}

// 0x0000000140238630 thunk vdtor:Object_140238630
