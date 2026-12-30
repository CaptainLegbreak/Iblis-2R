#include <xmmintrin.h>

typedef __declspec(align(1)) __m128 Vector4;
struct Transform_140712C40
{
    Vector4 a00[4];                         // 0x00
};
struct Body_140712C40
{
    char aUnk0x000[0xF0];                   // 0x000
    Transform_140712C40 tCenter;            // 0x0F0
    char aUnk0x130[0x38];                   // 0x130
    float fInvMass;                         // 0x168
    char aUnk0x16C[0x54];                   // 0x16C
};
struct Joint1_140712C40 { char a[0x60]; };
struct Joint2_140712C40 { char a[0x110]; };
struct Joint4_140712C40 { char a[0x120]; };
struct Joint5_140712C40 { char a[0x1D0]; };
struct Joint6_140712C40 { char a[0x2E0]; };
struct Joint7_140712C40 { char a[0x310]; };
struct Joint8_140712C40 { char a[0x180]; };
struct Joint9_140712C40 { char a[0x200]; };
struct World_140712C40
{
    char aUnk0x000[0x5F8];                  // 0x000
    Body_140712C40* pBodies;                // 0x5F8
    char aUnk0x600[0x118];                  // 0x600
    Joint1_140712C40* pJoints1;             // 0x718
    char aUnk0x720[0x10];                   // 0x720
    Joint2_140712C40* pJoints2;             // 0x730
    char aUnk0x738[0x28];                   // 0x738
    Joint4_140712C40* pJoints4;             // 0x760
    char aUnk0x768[0x10];                   // 0x768
    Joint5_140712C40* pJoints5;             // 0x778
    char aUnk0x780[0x10];                   // 0x780
    Joint6_140712C40* pJoints6;             // 0x790
    char aUnk0x798[0x10];                   // 0x798
    Joint7_140712C40* pJoints7;             // 0x7A8
    char aUnk0x7B0[0x10];                   // 0x7B0
    Joint8_140712C40* pJoints8;             // 0x7C0
    char aUnk0x7C8[0x10];                   // 0x7C8
    Joint9_140712C40* pJoints9;             // 0x7D8
};
struct JointEdge_140712C40
{
    int nBody;                              // 0x00
    int nPrev;                              // 0x04
    int nNext;                              // 0x08
};
struct Joint_140712C40
{
    char aUnk0x00[0x10];                    // 0x00
    Transform_140712C40 tCenterA;           // 0x10
    Transform_140712C40 tCenterB;           // 0x50
    float fInvMassA;                        // 0x90
    float fInvMassB;                        // 0x94
    char aUnk0x98[0xC];                     // 0x98
    signed char nType;                      // 0xA4
    char aUnk0xA5[3];                       // 0xA5
    int nIndex;                             // 0xA8
    int nAC;                                // 0xAC
    JointEdge_140712C40 aEdges[2];          // 0xB0
};
struct Step_140712C40;

static __declspec(noinline) void sub_000000014072DB50(Joint1_140712C40* pJoint, const Body_140712C40* pA, const Body_140712C40* pB, Joint_140712C40* pBase, const Step_140712C40* pStep)
{
    extern void Sink(void*, const void*, void*, const void*);
    Sink(pJoint, pB, pBase, pStep);
    Sink(pStep ? pJoint : nullptr, pB, pBase, pStep);
}
void sub_0000000140736D40(Joint2_140712C40* pJoint, const Body_140712C40* pA, const Body_140712C40* pB, Joint_140712C40* pBase, const Step_140712C40* pStep);   // 0x0000000140736D40
void sub_000000014072DEC0(Joint4_140712C40* pJoint, const Body_140712C40* pB, Joint_140712C40* pBase, const Step_140712C40* pStep);   // 0x000000014072DEC0
void sub_0000000140737C90(Joint5_140712C40* pJoint, const Body_140712C40* pA, const Body_140712C40* pB, Joint_140712C40* pBase, const Step_140712C40* pStep);   // 0x0000000140737C90
void sub_000000014072E530(Joint6_140712C40* pJoint, const Body_140712C40* pA, const Body_140712C40* pB, Joint_140712C40* pBase, const Step_140712C40* pStep);   // 0x000000014072E530
void sub_00000001407314D0(Joint7_140712C40* pJoint, const Body_140712C40* pA, const Body_140712C40* pB, Joint_140712C40* pBase, const Step_140712C40* pStep);   // 0x00000001407314D0
void sub_000000014072C350(Joint8_140712C40* pJoint, const Body_140712C40* pA, const Body_140712C40* pB, Joint_140712C40* pBase, const Step_140712C40* pStep);   // 0x000000014072C350
void sub_00000001407345A0(Joint9_140712C40* pJoint, const Body_140712C40* pA, const Body_140712C40* pB, Joint_140712C40* pBase, const Step_140712C40* pStep);   // 0x00000001407345A0

// Gets a joint of any kind ready for a step.
// 0x0000000140712C40
void sub_0000000140712C40(Joint_140712C40* pJoint, World_140712C40* pWorld, const Step_140712C40* pStep)
{
    const Body_140712C40* const pB = &pWorld->pBodies[pJoint->aEdges[1].nBody];
    const Body_140712C40* const pA = &pWorld->pBodies[pJoint->aEdges[0].nBody];
    pJoint->fInvMassA = pA->fInvMass;
    pJoint->fInvMassB = pB->fInvMass;
    pJoint->tCenterA = pA->tCenter;
    pJoint->tCenterB = pB->tCenter;
    switch (pJoint->nType)
    {
    case 1:
        sub_000000014072DB50(&pWorld->pJoints1[pJoint->nIndex], pA, pB, pJoint, pStep);
        break;
    case 2:
        sub_0000000140736D40(&pWorld->pJoints2[pJoint->nIndex], pA, pB, pJoint, pStep);
        break;
    case 3:
        break;
    case 4:
        sub_000000014072DEC0(&pWorld->pJoints4[pJoint->nIndex], pB, pJoint, pStep);
        break;
    case 5:
        sub_0000000140737C90(&pWorld->pJoints5[pJoint->nIndex], pA, pB, pJoint, pStep);
        break;
    case 6:
        sub_000000014072E530(&pWorld->pJoints6[pJoint->nIndex], pA, pB, pJoint, pStep);
        break;
    case 7:
        sub_00000001407314D0(&pWorld->pJoints7[pJoint->nIndex], pA, pB, pJoint, pStep);
        break;
    case 8:
        sub_000000014072C350(&pWorld->pJoints8[pJoint->nIndex], pA, pB, pJoint, pStep);
        break;
    case 9:
        sub_00000001407345A0(&pWorld->pJoints9[pJoint->nIndex], pA, pB, pJoint, pStep);
        break;
    }
}
