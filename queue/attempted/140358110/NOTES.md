
## 2r-cx7a (claude), 2026-12-24 04:00:55Z

Right length, everything equal but the loop's entry test: original has movzx ecx,word [rax]; ...; cmp di,cx; jae; mov r15d,ecx, ours movzx r15d; test r15,r15; je. The fifth parameter reused as the length read is what gives the frame. Tried short counters, a Read() helper, memcpy, limits in a local, empty loops.
