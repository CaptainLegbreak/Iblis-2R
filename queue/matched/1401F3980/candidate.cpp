#include "D2R/Allocator.h"

struct ListNode;
void sub_00000001401F5700(ListNode* pNode);   // 0x00000001401F5700
struct Object239750;
void sub_00000001401F4AA0(Object239750* self);   // 0x00000001401F4AA0
struct Table_1401F4E30;
void sub_00000001401F4E30(Table_1401F4E30* pThis);   // 0x00000001401F4E30

struct Bucket_1401F3980
{
    void* unk0x00[2];
    unsigned long long nFirst;              // 0x10: the first node; bit 0 is set at the end of the chain
};
// A hash map whose nodes also hang in one list.
struct __declspec(novtable) Map_1401F3980
{
    virtual void Remove(void* pNode);
    char tList[0x18];                       // 0x08
    int nCount;                             // 0x20
    int unk0x24;
    unsigned int nBuckets;                  // 0x28
    Bucket_1401F3980* pBuckets;             // 0x30
    char unk0x38[0x10];

    __forceinline void Clear()
    {
        nCount = 0;
        sub_00000001401F5700((ListNode*)tList);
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
struct __declspec(novtable) MapA_1401F3980 : Map_1401F3980
{
    __forceinline ~MapA_1401F3980() { sub_00000001401F4E30((Table_1401F4E30*)this); }
};
struct __declspec(novtable) MapB_1401F3980 : Map_1401F3980
{
    __forceinline ~MapB_1401F3980()
    {
        Clear();
        sub_00000001401F4AA0((Object239750*)this);
    }
};

struct Base_1401F3980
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
    virtual ~Base_1401F3980() {}
};
struct Object_1401F3980 : Base_1401F3980
{
    MapA_1401F3980 t008;                    // 0x08
    MapA_1401F3980 t050;                    // 0x50
    MapB_1401F3980 t098;                    // 0x98

    Object_1401F3980();
    void Vf0() override;   // 0x00000001401F3AE0
    void Vf1() override;   // 0x00000001401F3C00
    void Vf2() override;   // 0x00000001401F3CB0
    void Vf3() override;   // 0x00000001401F3E60
    void Vf4() override;   // 0x00000001401F3FA0
    void Vf5() override;   // 0x00000001401F4010
    void Vf6() override;   // 0x00000001401F42A0
    void Vf7() override;   // 0x00000001401F4220
    void Vf8() override;   // 0x00000001401F3AC0
    void Vf9() override;   // 0x00000001401F3AD0
    void Vf10() override;   // 0x00000001401F41B0
    ~Object_1401F3980() override { t008.Clear(); }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1401F3980::Object_1401F3980() {}

// 0x00000001401F3980 thunk vdtor:Object_1401F3980
