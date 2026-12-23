// sub_00000001412E9F00 from the published source of PCRE 8.41 (sljit/sljitNativeX86_common.c).
// It is PCRE's own code, cut down to the declarations this function needs, and not a reconstruction.
// Stack-less Just-In-Time compiler. Copyright Zoltan Herczeg (hzmester@freemail.hu). All rights reserved.
// Distributed under the "BSD" licence of PCRE; its conditions and disclaimer are in NOTICE-PCRE.txt.
// sub_00000001412E9F00 is sljit's emit_op1.
// iblis: lang:c


#define SLJIT_UNLIKELY(x)	(x)
#define SLJIT_API_FUNC_ATTRIBUTE static
typedef unsigned char sljit_u8;
typedef signed char sljit_s8;
typedef unsigned short int sljit_u16;
typedef signed short int sljit_s16;
typedef unsigned int sljit_u32;
typedef signed int sljit_s32;
typedef unsigned __int64 sljit_uw;
typedef __int64 sljit_sw;
#define SLJIT_NUMBER_OF_REGISTERS 13
#define SLJIT_LOCALS_OFFSET_BASE (compiler->locals_offset)
#define SLJIT_LOCALS_OFFSET (SLJIT_LOCALS_OFFSET_BASE)
#define SLJIT_ASSERT(x) \
	do { } while (0)
#define SLJIT_COMPILE_ASSERT(x, description) \
	switch(0) { case 0: case ((x) ? 1 : 0): break; }
#define SLJIT_SUCCESS			0
#define SLJIT_UNUSED		0
#define SLJIT_SP	(SLJIT_NUMBER_OF_REGISTERS + 1)
struct sljit_memory_fragment {
	struct sljit_memory_fragment *next;
	sljit_uw used_size;
	sljit_u8 memory[1];
};
struct sljit_label {
	struct sljit_label *next;
	sljit_uw addr;
	sljit_uw size;
};
struct sljit_jump {
	struct sljit_jump *next;
	sljit_uw addr;
	sljit_sw flags;
	union {
		sljit_uw target;
		struct sljit_label* label;
	} u;
};
struct sljit_const {
	struct sljit_const *next;
	sljit_uw addr;
};
struct sljit_compiler {
	sljit_s32 error;
	sljit_s32 options;
	struct sljit_label *labels;
	struct sljit_jump *jumps;
	struct sljit_const *consts;
	struct sljit_label *last_label;
	struct sljit_jump *last_jump;
	struct sljit_const *last_const;
	void *allocator_data;
	struct sljit_memory_fragment *buf;
	struct sljit_memory_fragment *abuf;
	sljit_s32 scratches;
	sljit_s32 saveds;
	sljit_s32 fscratches;
	sljit_s32 fsaveds;
	sljit_s32 local_size;
	sljit_uw size;
	sljit_uw executable_offset;
	sljit_uw executable_size;
	sljit_s32 mode32;
	sljit_s32 locals_offset;
};
#define SLJIT_MEM		0x80
#define SLJIT_MEM1(r1)		(SLJIT_MEM | (r1))
#define SLJIT_IMM		0x40
#define SLJIT_I32_OP		0x100
#define SLJIT_SET_Z			0x0200
#define SLJIT_OP1_BASE			32
#define SLJIT_MOV			(SLJIT_OP1_BASE + 0)
#define SLJIT_MOV_U8			(SLJIT_OP1_BASE + 1)
#define SLJIT_MOV_S8			(SLJIT_OP1_BASE + 2)
#define SLJIT_MOV_U16			(SLJIT_OP1_BASE + 3)
#define SLJIT_MOV_S16			(SLJIT_OP1_BASE + 4)
#define SLJIT_MOV_U32			(SLJIT_OP1_BASE + 5)
#define SLJIT_MOV_S32			(SLJIT_OP1_BASE + 6)
#define SLJIT_MOV_P			(SLJIT_OP1_BASE + 7)
#define SLJIT_MOVU			(SLJIT_OP1_BASE + 8)
#define SLJIT_MOVU_U8			(SLJIT_OP1_BASE + 9)
#define SLJIT_MOVU_S16			(SLJIT_OP1_BASE + 12)
#define SLJIT_MOVU_U32			(SLJIT_OP1_BASE + 13)
#define SLJIT_MOVU_S32			(SLJIT_OP1_BASE + 14)
#define SLJIT_MOVU_P			(SLJIT_OP1_BASE + 15)
#define SLJIT_NOT			(SLJIT_OP1_BASE + 16)
#define SLJIT_NEG			(SLJIT_OP1_BASE + 17)
#define SLJIT_CLZ			(SLJIT_OP1_BASE + 18)
#define CHECK_ERROR() \
	do { \
		if (SLJIT_UNLIKELY(compiler->error)) \
			return compiler->error; \
	} while (0)
#define FAIL_IF(expr) \
	do { \
		if (SLJIT_UNLIKELY(expr)) \
			return compiler->error; \
	} while (0)
#define VARIABLE_FLAG_SHIFT (10)
#define VARIABLE_FLAG_MASK (0x3f << VARIABLE_FLAG_SHIFT)
#define GET_OPCODE(op) \
	((op) & ~(SLJIT_I32_OP | SLJIT_SET_Z | VARIABLE_FLAG_MASK))
#define HAS_FLAGS(op) \
	((op) & (SLJIT_SET_Z | VARIABLE_FLAG_MASK))
#define GET_ALL_FLAGS(op) \
	((op) & (SLJIT_I32_OP | SLJIT_SET_Z | VARIABLE_FLAG_MASK))
#define TYPE_CAST_NEEDED(op) \
	(((op) >= SLJIT_MOV_U8 && (op) <= SLJIT_MOV_S16) || ((op) >= SLJIT_MOVU_U8 && (op) <= SLJIT_MOVU_S16))
#define REG_MASK		0x3f
#define OFFS_REG(reg)		(((reg) >> 8) & REG_MASK)
#define OFFS_REG_MASK		(REG_MASK << 8)
#define FAST_IS_REG(reg)	((reg) <= REG_MASK)
#define ADJUST_LOCAL_OFFSET(p, i) \
	if ((p) == (SLJIT_MEM1(SLJIT_SP))) \
		(i) += SLJIT_LOCALS_OFFSET;
#define CHECK(x)
#define TMP_REG1	(SLJIT_NUMBER_OF_REGISTERS + 2)
static const sljit_u8 reg_map[SLJIT_NUMBER_OF_REGISTERS + 4] = {
	0, 0, 2, 1, 10, 11, 12, 5, 13, 14, 15, 7, 6, 3, 4, 8, 9
};
static const sljit_u8 reg_lmap[SLJIT_NUMBER_OF_REGISTERS + 4] = {
	0, 0, 2, 1, 2,  3,  4,  5,  5, 6,  7,  7, 6, 3, 4, 0, 1
};
#define REX_B		0x41
#define HALFWORD_MAX 0x7fffffffll
#define HALFWORD_MIN -0x80000000ll
#define NOT_HALFWORD(x)		((x) > HALFWORD_MAX || (x) < HALFWORD_MIN)
#define CHECK_EXTRA_REGS(p, w, do)
#define ADD		(  0 << 3)
#define ADD_EAX_i32	0x05
#define ADD_r_rm	0x03
#define ADD_rm_r	0x01
#define MOV_r_rm	0x8b
#define MOV_r_i32	0xb8
#define MOV_rm_r	0x89
#define MOV_rm_i32	0xc7
#define NEG_rm		(  3 << 3)
#define NOT_rm		(  2 << 3)
#define OR_r_rm		0x0b
#define PREFETCH	0x18
#define GROUP_0F	0x0f
#define GROUP_F7	0xf7
#define EMIT_MOV(compiler, dst, dstw, src, srcw) \
	FAIL_IF(emit_mov(compiler, dst, dstw, src, srcw));

#define emit_load_imm64 sub_00000001412E8730
sljit_s32 sub_00000001412E8730(struct sljit_compiler *compiler, sljit_s32 reg, sljit_sw imm);   // 0x00000001412E8730
// iblis: differs this is PCRE's own prototype; the record names the types its own way
#define emit_do_imm32 sub_00000001412E8CF0
sljit_s32 sub_00000001412E8CF0(struct sljit_compiler *compiler, sljit_u8 rex, sljit_u8 opcode, sljit_sw imm);   // 0x00000001412E8CF0
// iblis: differs this is PCRE's own prototype; the record names the types its own way
#define emit_x86_instruction sub_00000001412E8D80
sljit_u8* sub_00000001412E8D80(struct sljit_compiler *compiler, sljit_s32 size, sljit_s32 a, sljit_sw imma, sljit_s32 b, sljit_sw immb);   // 0x00000001412E8D80
// iblis: differs this is PCRE's own prototype; the record names the types its own way
#define emit_mov_int sub_00000001412E9590
sljit_s32 sub_00000001412E9590(struct sljit_compiler *compiler, sljit_s32 sign, sljit_s32 dst, sljit_sw dstw, sljit_s32 src, sljit_sw srcw);   // 0x00000001412E9590
// iblis: differs this is PCRE's own prototype; the record names the types its own way
#define emit_mov_byte sub_00000001412E98F0
sljit_s32 sub_00000001412E98F0(struct sljit_compiler *compiler, sljit_s32 sign, sljit_s32 dst, sljit_sw dstw, sljit_s32 src, sljit_sw srcw);   // 0x00000001412E98F0
// iblis: differs this is PCRE's own prototype; the record names the types its own way
#define emit_mov_half sub_00000001412E9A40
sljit_s32 sub_00000001412E9A40(struct sljit_compiler *compiler, sljit_s32 sign, sljit_s32 dst, sljit_sw dstw, sljit_s32 src, sljit_sw srcw);   // 0x00000001412E9A40
// iblis: differs this is PCRE's own prototype; the record names the types its own way
#define emit_unary sub_00000001412E9B70
sljit_s32 sub_00000001412E9B70(struct sljit_compiler *compiler, sljit_u8 opcode, sljit_s32 dst, sljit_sw dstw, sljit_s32 src, sljit_sw srcw);   // 0x00000001412E9B70
// iblis: differs this is PCRE's own prototype; the record names the types its own way
sljit_s32 emit_clz(struct sljit_compiler *compiler, sljit_s32 op_flags, sljit_s32 dst, sljit_sw dstw, sljit_s32 src, sljit_sw srcw);   // 0x00000001412E9CC0
// iblis: differs this is PCRE's own prototype; the record names the types its own way
sljit_s32 emit_cum_binary(struct sljit_compiler *compiler, sljit_u8 op_rm, sljit_u8 op_mr, sljit_u8 op_imm, sljit_u8 op_eax_imm, sljit_s32 dst, sljit_sw dstw, sljit_s32 src1, sljit_sw src1w, sljit_s32 src2, sljit_sw src2w);   // 0x00000001412EA510
// iblis: differs this is PCRE's own prototype; the record names the types its own way

static sljit_s32 emit_mov(struct sljit_compiler *compiler, sljit_s32 dst, sljit_sw dstw, sljit_s32 src, sljit_sw srcw);
// The link inlined emit_mov at some calls and kept it as a call at others; those use the recorded function.
sljit_s32 sub_00000001412E9730(struct sljit_compiler *compiler, sljit_s32 dst, sljit_sw dstw, sljit_s32 src, sljit_sw srcw);   // 0x00000001412E9730
// iblis: differs this is PCRE's own prototype; the record names the types its own way


static __forceinline sljit_s32 emit_mov(struct sljit_compiler *compiler, sljit_s32 dst, sljit_sw dstw, sljit_s32 src, sljit_sw srcw)
{
	sljit_u8* inst;

	SLJIT_ASSERT(dst != SLJIT_UNUSED);

	if (FAST_IS_REG(src)) {
		inst = emit_x86_instruction(compiler, 1, src, 0, dst, dstw);
		FAIL_IF(!inst);
		*inst = MOV_rm_r;
		return SLJIT_SUCCESS;
	}
	if (src & SLJIT_IMM) {
		if (FAST_IS_REG(dst)) {
			if (!compiler->mode32) {
				if (NOT_HALFWORD(srcw))
					return emit_load_imm64(compiler, dst, srcw);
			}
			else
				return emit_do_imm32(compiler, (reg_map[dst] >= 8) ? REX_B : 0, MOV_r_i32 + reg_lmap[dst], srcw);
		}
		if (!compiler->mode32 && NOT_HALFWORD(srcw)) {
			/* Immediate to memory move. Only SLJIT_MOV operation copies
			   an immediate directly into memory so TMP_REG1 can be used. */
			FAIL_IF(emit_load_imm64(compiler, TMP_REG1, srcw));
			inst = emit_x86_instruction(compiler, 1, TMP_REG1, 0, dst, dstw);
			FAIL_IF(!inst);
			*inst = MOV_rm_r;
			return SLJIT_SUCCESS;
		}
		inst = emit_x86_instruction(compiler, 1, SLJIT_IMM, srcw, dst, dstw);
		FAIL_IF(!inst);
		*inst = MOV_rm_i32;
		return SLJIT_SUCCESS;
	}
	if (FAST_IS_REG(dst)) {
		inst = emit_x86_instruction(compiler, 1, dst, 0, src, srcw);
		FAIL_IF(!inst);
		*inst = MOV_r_rm;
		return SLJIT_SUCCESS;
	}

	/* Memory to memory move. Only SLJIT_MOV operation copies
	   data from memory to memory so TMP_REG1 can be used. */
	inst = emit_x86_instruction(compiler, 1, TMP_REG1, 0, src, srcw);
	FAIL_IF(!inst);
	*inst = MOV_r_rm;
	inst = emit_x86_instruction(compiler, 1, TMP_REG1, 0, dst, dstw);
	FAIL_IF(!inst);
	*inst = MOV_rm_r;
	return SLJIT_SUCCESS;
}

static sljit_s32 emit_prefetch(struct sljit_compiler *compiler, sljit_s32 op, sljit_s32 src, sljit_sw srcw)
{
	sljit_u8* inst;

	compiler->mode32 = 1;

	inst = emit_x86_instruction(compiler, 2, 0, 0, src, srcw);
	FAIL_IF(!inst);
	*inst++ = GROUP_0F;
	*inst++ = PREFETCH;

	if (op >= SLJIT_MOV_U8 && op <= SLJIT_MOV_S8)
		*inst |= (3 << 3);
	else if (op >= SLJIT_MOV_U16 && op <= SLJIT_MOV_S16)
		*inst |= (2 << 3);
	else
		*inst |= (1 << 3);

	return SLJIT_SUCCESS;
}

static __forceinline sljit_s32 emit_not_with_flags(struct sljit_compiler *compiler, sljit_s32 dst, sljit_sw dstw, sljit_s32 src, sljit_sw srcw)
{
	sljit_u8* inst;

	if (dst == SLJIT_UNUSED)
		dst = TMP_REG1;

	if (FAST_IS_REG(dst)) {
		FAIL_IF(sub_00000001412E9730(compiler, dst, 0, src, srcw));
		inst = emit_x86_instruction(compiler, 1, 0, 0, dst, 0);
		FAIL_IF(!inst);
		*inst++ = GROUP_F7;
		*inst |= NOT_rm;
		inst = emit_x86_instruction(compiler, 1, dst, 0, dst, 0);
		FAIL_IF(!inst);
		*inst = OR_r_rm;
		return SLJIT_SUCCESS;
	}

	FAIL_IF(sub_00000001412E9730(compiler, TMP_REG1, 0, src, srcw));
	inst = emit_x86_instruction(compiler, 1, 0, 0, TMP_REG1, 0);
	FAIL_IF(!inst);
	*inst++ = GROUP_F7;
	*inst |= NOT_rm;
	inst = emit_x86_instruction(compiler, 1, TMP_REG1, 0, TMP_REG1, 0);
	FAIL_IF(!inst);
	*inst = OR_r_rm;
	FAIL_IF(emit_mov(compiler, dst, dstw, TMP_REG1, 0));
	return SLJIT_SUCCESS;
}

// 0x00000001412E9F00
sljit_s32 sub_00000001412E9F00(struct sljit_compiler *compiler, sljit_s32 op, sljit_s32 dst, sljit_sw dstw, sljit_s32 src, sljit_sw srcw)
{
	sljit_s32 update = 0;
	sljit_s32 op_flags = GET_ALL_FLAGS(op);
#	define src_is_ereg 0

	CHECK_ERROR();
	CHECK(check_sljit_op1(compiler, op, dst, dstw, src, srcw));
	ADJUST_LOCAL_OFFSET(dst, dstw);
	ADJUST_LOCAL_OFFSET(src, srcw);

	CHECK_EXTRA_REGS(dst, dstw, dst_is_ereg = 1);
	CHECK_EXTRA_REGS(src, srcw, src_is_ereg = 1);
	compiler->mode32 = op_flags & SLJIT_I32_OP;

	if (dst == SLJIT_UNUSED && !HAS_FLAGS(op)) {
		if (op <= SLJIT_MOV_P && (src & SLJIT_MEM))
			return emit_prefetch(compiler, op, src, srcw);
		return SLJIT_SUCCESS;
	}

	op = GET_OPCODE(op);

	if (op >= SLJIT_MOV && op <= SLJIT_MOVU_P) {
		compiler->mode32 = 0;

		if (op_flags & SLJIT_I32_OP) {
			if (FAST_IS_REG(src) && src == dst) {
				if (!TYPE_CAST_NEEDED(op))
					return SLJIT_SUCCESS;
			}
			if (op == SLJIT_MOV_S32 && (src & SLJIT_MEM))
				op = SLJIT_MOV_U32;
			if (op == SLJIT_MOVU_S32 && (src & SLJIT_MEM))
				op = SLJIT_MOVU_U32;
			if (op == SLJIT_MOV_U32 && (src & SLJIT_IMM))
				op = SLJIT_MOV_S32;
			if (op == SLJIT_MOVU_U32 && (src & SLJIT_IMM))
				op = SLJIT_MOVU_S32;
		}

		SLJIT_COMPILE_ASSERT(SLJIT_MOV + 8 == SLJIT_MOVU, movu_offset);
		if (op >= SLJIT_MOVU) {
			update = 1;
			op -= 8;
		}

		if (src & SLJIT_IMM) {
			switch (op) {
			case SLJIT_MOV_U8:
				srcw = (sljit_u8)srcw;
				break;
			case SLJIT_MOV_S8:
				srcw = (sljit_s8)srcw;
				break;
			case SLJIT_MOV_U16:
				srcw = (sljit_u16)srcw;
				break;
			case SLJIT_MOV_S16:
				srcw = (sljit_s16)srcw;
				break;
			case SLJIT_MOV_U32:
				srcw = (sljit_u32)srcw;
				break;
			case SLJIT_MOV_S32:
				srcw = (sljit_s32)srcw;
				break;
			}
		}


		switch (op) {
		case SLJIT_MOV:
		case SLJIT_MOV_P:
			FAIL_IF(sub_00000001412E9730(compiler, dst, dstw, src, srcw));
			break;
		case SLJIT_MOV_U8:
			FAIL_IF(emit_mov_byte(compiler, 0, dst, dstw, src, srcw));
			break;
		case SLJIT_MOV_S8:
			FAIL_IF(emit_mov_byte(compiler, 1, dst, dstw, src, srcw));
			break;
		case SLJIT_MOV_U16:
			FAIL_IF(emit_mov_half(compiler, 0, dst, dstw, src, srcw));
			break;
		case SLJIT_MOV_S16:
			FAIL_IF(emit_mov_half(compiler, 1, dst, dstw, src, srcw));
			break;
		case SLJIT_MOV_U32:
			FAIL_IF(emit_mov_int(compiler, 0, dst, dstw, src, srcw));
			break;
		case SLJIT_MOV_S32:
			FAIL_IF(emit_mov_int(compiler, 1, dst, dstw, src, srcw));
			break;
		}


		if (SLJIT_UNLIKELY(update) && (src & SLJIT_MEM) && !src_is_ereg && (src & REG_MASK)) {
			if ((src & OFFS_REG_MASK) != 0) {
				FAIL_IF(emit_cum_binary(compiler, ADD_r_rm, ADD_rm_r, ADD, ADD_EAX_i32,
						(src & REG_MASK), 0, (src & REG_MASK), 0, OFFS_REG(dst), 0));
			}
			else if (srcw != 0) {
				FAIL_IF(emit_cum_binary(compiler, ADD_r_rm, ADD_rm_r, ADD, ADD_EAX_i32,
						(src & REG_MASK), 0, (src & REG_MASK), 0, SLJIT_IMM, srcw));
			}
		}

		if (SLJIT_UNLIKELY(update) && (dst & SLJIT_MEM) && (dst & REG_MASK)) {
			if ((dst & OFFS_REG_MASK) != 0) {
				FAIL_IF(emit_cum_binary(compiler, ADD_r_rm, ADD_rm_r, ADD, ADD_EAX_i32,
						(dst & REG_MASK), 0, (dst & REG_MASK), 0, OFFS_REG(dst), 0));
			}
			else if (dstw != 0) {
				FAIL_IF(emit_cum_binary(compiler, ADD_r_rm, ADD_rm_r, ADD, ADD_EAX_i32,
						(dst & REG_MASK), 0, (dst & REG_MASK), 0, SLJIT_IMM, dstw));
			}
		}
		return SLJIT_SUCCESS;
	}

	switch (op) {
	case SLJIT_NOT:
		if (SLJIT_UNLIKELY(op_flags & SLJIT_SET_Z))
			return emit_not_with_flags(compiler, dst, dstw, src, srcw);
		return emit_unary(compiler, NOT_rm, dst, dstw, src, srcw);

	case SLJIT_NEG:
		return emit_unary(compiler, NEG_rm, dst, dstw, src, srcw);

	case SLJIT_CLZ:
		return emit_clz(compiler, op_flags, dst, dstw, src, srcw);
	}

	return SLJIT_SUCCESS;

#	undef src_is_ereg
}
