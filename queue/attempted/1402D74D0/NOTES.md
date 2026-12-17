
## 2r-lanes0709-esk (esk), 2026-12-16 22:38:07

One faithful source compile raw208/norm194 vs192. Own covered jump table independently read through guarded inspector:1->byte2,2->byte3,3->byte0,4->byte1,5/6/7 assertdefault,8->byte4,9->byte5. kind>=16 separately asserts. Original finalint3+9B immediately followed table+9C. Candidate finalint3+A9, two-byte alignmentNOP+AA, table+AC. Dropping14B assertion message setup leaves table+9E; must repad4B table by removing2B NOP to recover+9C. Existing normalizer leaves thatNOP. Concrete embedded-jumptable alignment gap, not source semantics. Parent notified; no steering/padding adopted.
