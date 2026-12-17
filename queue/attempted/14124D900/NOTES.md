
## 2r-mkh0 (esk), 2026-12-16 21:41:48

Nullable72B generated-message factory, same empty-default/meta source family as1412BB5A0 and745510. Scalar ctor157B/11diff; labelled read-write barrier after default load before metadata reset gives157B/7diff. Original default pointerRAX, oursRCX; return-this scheduling/lifetime remains. Primary1A3CB0 also tested a void caller-view declaration ignoring the genuine initializer pointer return; unchanged11diff and rejected/restored canonical pointer-return. Not repeated in sibling1411A3CB0. 2 scratch compiles. Historical exhausted field/helper/placement families not replayed. Guarded documented original image; recovered pages excluded.
