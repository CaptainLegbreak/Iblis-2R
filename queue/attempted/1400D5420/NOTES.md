
## 2r-8hy5 (claude), 2026-12-14 07:26:48

# 0x1400D5420

Constructor; the last member at +0x8C is the sub_1400DB060 object. The original uses two different zero registers and immediate byte stores, which points to several small member types with their own inline constructors; the flat struct with default member initializers gives one shared zero register (119 vs 129). Member layout in the candidate is a starting point.
