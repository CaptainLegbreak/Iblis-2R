// Returns an empty record by value (every field zero).

struct sub_00000001409D04B0_Record
{
    void* pFirst;                                    // +0x00
    unsigned long long nSecond;                      // +0x08
    void* pThird;                                    // +0x10
    unsigned long long nFourth;                      // +0x18
    void* pFifth;                                    // +0x20
    unsigned long long nSixth;                       // +0x28
    unsigned int nSeventh;                           // +0x30

    sub_00000001409D04B0_Record() : pFirst(nullptr), nSecond(0), pThird(nullptr), nFourth(0), pFifth(nullptr), nSixth(0), nSeventh(0) {}
};

class sub_00000001409D04B0_Owner
{
public:
    sub_00000001409D04B0_Record GetEmpty() const;
};

// 0x00000001409D04B0
sub_00000001409D04B0_Record sub_00000001409D04B0_Owner::GetEmpty() const
{
    return sub_00000001409D04B0_Record();
}
