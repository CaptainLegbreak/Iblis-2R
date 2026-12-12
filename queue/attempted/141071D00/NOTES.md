
## 2r-whbo (claude), 2026-12-12 07:10:30

Parked: 2*x*(y+z) + 2*y*z over floats at +0x60/+0x64/+0x68. Our build computes the same instructions but with xmm0 and xmm2
swapped (the product lands in xmm0, the sum in xmm2). Every ordering tried (terms swapped, named locals, a Vec3 reference,
2.0f on either side) gives the same allocation. Register choice, not source shape; same class as 0x1400A1040 and 0x140F15730.
