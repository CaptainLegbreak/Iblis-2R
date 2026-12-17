
## 2r-lanes0709-esk (esk), 2026-12-17 13:00:29

Three probes: ternary owner ID/type produces176B/25 operand/order bytes; explicit null-first branch gives174/native176. Native null owner has MOV R9D,-1 while ours LEA R9D,[RAX-1], followed by matching R8D LEA+6; later native snapshot uses EDX/sourceEAX and final created pointer RCX/sourceRAX. Assignment order swap inert. Complete called protected payload routine not investigated or reconstructed; opaque declaration only.
