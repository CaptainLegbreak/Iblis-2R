// Sets the singleton's two vector pairs ({b, a} and {d, c}) and its flag.
// iblis: std:c++17
#include <optional>
#include <utility>

struct Vector3_1405F2220
{
    float x;
    float y;
    float z;
};

struct Instance_1415BB0D0
{
    char aUnknown00000[0x12760];
    std::optional<std::pair<Vector3_1405F2220, Vector3_1405F2220>> tPair12760;     // 0x12760
    char aUnknown1277C[0x129D0 - 0x1277C];
    std::optional<std::pair<Vector3_1405F2220, Vector3_1405F2220>> tPair129D0;     // 0x129D0
    char aUnknown129EC[0x13A80 - 0x129EC];
    int nFlag;                                          // 0x13A80
};

Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30

// 0x00000001405F2220
void sub_00000001405F2220(const Vector3_1405F2220& rA, const Vector3_1405F2220& rB, const Vector3_1405F2220& rC,
                          const Vector3_1405F2220& rD, bool bFlag)
{
    Vector3_1405F2220 tA = rA;
    Vector3_1405F2220 tB = rB;
    Vector3_1405F2220 tC = rC;
    Vector3_1405F2220 tD = rD;
    std::pair<Vector3_1405F2220, Vector3_1405F2220> tFirst(tB, tA);
    std::pair<Vector3_1405F2220, Vector3_1405F2220> tSecond(tD, tC);
    Instance_1415BB0D0* pInstance = sub_000000014085BA30();
    pInstance->tPair12760 = tFirst;
    pInstance->tPair129D0 = tSecond;
    pInstance->nFlag = bFlag;
}
