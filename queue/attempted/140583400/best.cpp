// Sets the singleton's two vector pairs ({b, a} and {d, c}) and its flag.
// iblis: std:c++17
#include <optional>
#include <utility>

struct Vector3_140583400
{
    float x;
    float y;
    float z;
};

struct Instance_14152C930
{
    char aUnknown00000[0x12760];
    std::optional<std::pair<Vector3_140583400, Vector3_140583400>> tPair12760;     // 0x12760
    char aUnknown1277C[0x129D0 - 0x1277C];
    std::optional<std::pair<Vector3_140583400, Vector3_140583400>> tPair129D0;     // 0x129D0
    char aUnknown129EC[0x13A80 - 0x129EC];
    int nFlag;                                          // 0x13A80
};

Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880

// 0x0000000140583400
void sub_0000000140583400(const Vector3_140583400& rA, const Vector3_140583400& rB, const Vector3_140583400& rC,
                          const Vector3_140583400& rD, bool bFlag)
{
    Vector3_140583400 tA = rA;
    Vector3_140583400 tB = rB;
    Vector3_140583400 tC = rC;
    Vector3_140583400 tD = rD;
    std::pair<Vector3_140583400, Vector3_140583400> tFirst(tB, tA);
    std::pair<Vector3_140583400, Vector3_140583400> tSecond(tD, tC);
    Instance_14152C930* pInstance = sub_00000001407EA880();
    pInstance->tPair12760 = tFirst;
    pInstance->tPair129D0 = tSecond;
    pInstance->nFlag = bFlag;
}
