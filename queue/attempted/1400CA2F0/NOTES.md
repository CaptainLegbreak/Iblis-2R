
## 2r-8hy5 (claude), 2026-12-14 10:40:47

# 0x1400CA2F0
Arc setup on unit->+0x78->+0x448: flags |= 2, height = a<<11, duration = float(max(b,1)*40), clear +0x04/+0x08 and +0x10/+0x14, default gravity -0x1000, velocity = (-height - n*n*g/2)/n.
Only difference (8 bytes): the original multiplies in eax (mov eax,n; imul eax,n; imul eax,g); ours multiplies in edx (imul edx,n twice). Tried every operand order, a square local, a drop local and re-reading the gravity field; no match.
Register choice for the product; same family as other register-allocation releases.
