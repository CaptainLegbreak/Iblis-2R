
## 2r-lanes0709-esk (esk), 2026-12-17 13:09:26

Two probes190raw,176normalized/native179, 2real7B assertion message setups removed. Semantic field-address tests and independent X/Y stores match, but native unitR8,xEDX,fieldRAX versus source unitRAX,xR8D,fieldRDX; native yECX versus sourceR8D. Register width/REX changes account for length difference; source branch data-null collapses into common null-unit test while native X accessor null-data path skips it. Explicit inline SetX/SetY wrappers inert. Field addresses represented by labelled unsigned integer addition to preserve actual wrap-to-null guards. No unsafe pointer arithmetic claim.
