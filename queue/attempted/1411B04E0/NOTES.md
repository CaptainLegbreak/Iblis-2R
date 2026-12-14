
## 2r-8hy5 (claude), 2026-12-14 11:32:13

# 0x1411B04E0
Protobuf serialize with three optional fields (1: sub_140713C40 on +0x18, 2: sub_140711FE0 on +0x20,
3: sub_140719C70 on the int at +0x28), then unknown fields via 0x140A6CCA0 (template 14072D870).
Logic matches. Three-field serializers in the original carry the output pointer in r8 (mov r8,rdx hoisted
before the first test); the template carries it in rdx, as do the two-field originals. Same as 0x141184970.
Family: register allocation.
