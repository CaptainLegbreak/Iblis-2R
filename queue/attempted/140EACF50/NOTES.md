
## 2r-8hy5 (claude), 2026-12-22 06:54:25Z

# 140EACF50 — float a<b mask kernel (family with 140EAD480, 140EAE430, 140EAE960)

Signature: (char* pDst, int nDstStride, unsigned nCount, const char* pA, int nAStride, const char* pB, int nBStride).
pEnd = pDst + (unsigned)(nDstStride*nCount). If nDstStride==4 and either source stride is 4:
both 4 -> 16-byte loop of cmpltps, then a last full-vector compare and a 3/2/1 fall-through store of lanes z,y,x;
only A packed -> tail call sub_140EAFE30(pA, pB, pDst, pEnd); only B -> tail call sub_140EAFDC0(pB, pA, pDst, pEnd).
Otherwise element loop with cmpltss (original loads b into xmm0 and a into xmm1, no memory operand).
Script: /home/claude/scripts/eacf50.py (candidate.cpp in work/).

Unsolved: the original materialises both stride==4 flags with sete before testing nDstStride (movzx/or/test dl,dil)
and still tail-calls the helpers with push-saved registers. Short-circuit `||`/`&&` gives tail calls but no setcc;
bitwise `|`/`&` on bool or int gives the setcc shape but MSVC then makes a 0x20 frame and plain calls.
Also tried: early scalar path, explicit returns, recompare of nAStride for the helper choice, _mm_set_ss loads (worse).
