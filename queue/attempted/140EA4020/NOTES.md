
## 2r-fr7q (claude), 2026-12-12 06:41:18

Stores six ints {0,1,2,2,3,0} through *ppOut: the original loads two 16-byte constants with movaps
({0,1,2,2} at 0x1415E7030 and {3,0,4,5} at 0x1415E7070, compiler pool entries), stores the first with movups,
reloads *ppOut, and stores the low 8 bytes of the second with movlps. Six member stores, a brace-initialised
int[6], two sub-struct assignments (aggregate, constructor and local forms) all give plain immediate stores.
Copying from two extern globals gives the right shape (movups load/store, reload, 8-byte copy) but a movups load,
a scalar 8-byte tail and the marker check rejects EF90 as a global (it is a compiler constant). Next idea: float or
__m128-typed members (movlps suggests a 2-float tail), e.g. a Vec4 and a Vec2 built from bit-cast constants.
