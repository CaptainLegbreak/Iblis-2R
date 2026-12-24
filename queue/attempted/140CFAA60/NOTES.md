
## 2r-cx7a (claude), 2026-12-24 05:03:26Z

3 bytes: at +0x14E, in the loop that looks for the panel above, the original sets up GetType's call as mov rdx,[rbx]; mov rcx,rbx; mov rdi,rax; call [rdx+0x58], here mov rdi,rax; mov rcx,rbx; mov rax,[rbx]; call [rax+0x58]. The panel and the wanted type are held in classes of one member: plain locals give the original's order but swap rsi/rdi and rbx/rdi in the whole function (42 bytes). Tried 72 combinations of loop forms, references, a cast helper, an empty loop, and 300 s of random search. Reference build: AttributeBallWidget::OnLoaded.
