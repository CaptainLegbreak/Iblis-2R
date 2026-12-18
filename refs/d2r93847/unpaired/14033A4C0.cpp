// Skills.cpp: true when 0x14033AD00 gives a different value when fed its own result for frame 0. Written from the
// disassembly.

struct D2UnitStrc;

int sub_000000014033AD00(const D2UnitStrc* pUnit, int nFrame);   // 0x000000014033AD00

// 0x000000014033A4C0
bool sub_000000014033A4C0(D2UnitStrc* pUnit)
{
    const int nFirst = sub_000000014033AD00(pUnit, 0);
    return nFirst != sub_000000014033AD00(pUnit, nFirst);
}
