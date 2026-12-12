
## 2r-8hpw (claude), 2026-12-12 21:54:20

# Sets a squared radius, its inverse, a zero offset, clears a pointer and stores flags

`this->a = r*r; this->b = 1.0f/r; this->c = 0.0f; this->p10 = nullptr; this->n54 = nFlags;` (float r in xmm1,
int in r8d). All the values are right; the schedule is not.

The original loads 1.0f into xmm2 first, squares into xmm0 (movaps + mulss, keeping r in xmm1), stores p10 (rax=0)
and n54, then stores a, zeroes xmm0 with xorps and stores b and then c from xmm0. Ours always stores the float zero
from the integer zero register (`mov [rcx+8],eax`) shared with the pointer store, and either divides first or
splits the constant load after the first store.

Tried: plain member stores in either order, the three floats as a struct with a constructor assigned from a
temporary, locals for the square and the inverse, the pointer and flags stores first. Untried: the three floats
reached through an inline setter taking the zero as a parameter from a float local the caller computes, or a
float zero that comes from a member of a constant struct.
