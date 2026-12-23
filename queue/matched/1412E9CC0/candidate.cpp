// emit_clz from the published source of PCRE 8.41 (sljit/sljitNativeX86_common.c).
// It is PCRE's own code, cut down to the declarations this function needs, and not a reconstruction.
// Stack-less Just-In-Time compiler. Copyright Zoltan Herczeg (hzmester@freemail.hu). All rights reserved.
// Distributed under the "BSD" licence of PCRE; its conditions and disclaimer are in NOTICE-PCRE.txt.
// sub_00000001412E8180 is sljit's emit_cmov_generic.
// iblis: lang:c

#include <intrin.h>

#define SLJIT_UNLIKELY(x)	(x)
#define SLJIT_INLINE __inline
#define SLJIT_UNUSED_ARG(arg) (void)arg
typedef unsigned char sljit_u8;
typedef unsigned int sljit_u32;
typedef signed int sljit_s32;
typedef unsigned __int64 sljit_uw;
typedef __int64 sljit_sw;
#define SLJIT_NUMBER_OF_REGISTERS 13
#define SLJIT_ASSERT(x) \
	do { } while (0)
#define SLJIT_SUCCESS			0
#define SLJIT_UNUSED		0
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
#define SLJIT_IMM		0x40
#define SLJIT_I32_OP		0x100
#define SLJIT_EQUAL			0
#define FAIL_IF(expr) \
	do { \
		if (SLJIT_UNLIKELY(expr)) \
			return compiler->error; \
	} while (0)
#define REG_MASK		0x3f
#define FAST_IS_REG(reg)	((reg) <= REG_MASK)
#define TMP_REG1	(SLJIT_NUMBER_OF_REGISTERS + 2)
#define TMP_REG2	(SLJIT_NUMBER_OF_REGISTERS + 3)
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
#define EX86_BIN_INS		0x0010
#define BSR_r_rm	(  0xbd)
#define CMOVE_r_rm	(  0x44)
#define MOV_r_rm	0x8b
#define MOV_r_i32	0xb8
#define MOV_rm_r	0x89
#define MOV_rm_i32	0xc7
#define XOR		(  6 << 3)
#define GROUP_0F	0x0f
#define EMIT_MOV(compiler, dst, dstw, src, srcw) \
	FAIL_IF(emit_mov(compiler, dst, dstw, src, srcw));

#define cpu_has_cmov g_0000000141D24608
extern sljit_s32 g_0000000141D24608;   // 0x0000000141D24608
sljit_s32 sub_00000001412E8180(struct sljit_compiler *compiler, sljit_s32 type, sljit_s32 dst_reg, sljit_s32 src, sljit_sw srcw);   // 0x00000001412E8180
// iblis: differs this is PCRE's own prototype; the record names the types its own way
#define emit_load_imm64 sub_00000001412E8730
sljit_s32 sub_00000001412E8730(struct sljit_compiler *compiler, sljit_s32 reg, sljit_sw imm);   // 0x00000001412E8730
// iblis: differs this is PCRE's own prototype; the record names the types its own way
#define emit_do_imm32 sub_00000001412E8CF0
sljit_s32 sub_00000001412E8CF0(struct sljit_compiler *compiler, sljit_u8 rex, sljit_u8 opcode, sljit_sw imm);   // 0x00000001412E8CF0
// iblis: differs this is PCRE's own prototype; the record names the types its own way
#define emit_x86_instruction sub_00000001412E8D80
sljit_u8* sub_00000001412E8D80(struct sljit_compiler *compiler, sljit_s32 size, sljit_s32 a, sljit_sw imma, sljit_s32 b, sljit_sw immb);   // 0x00000001412E8D80
// iblis: differs this is PCRE's own prototype; the record names the types its own way

static void get_cpu_features(void)
{
	sljit_u32 features;


	int CPUInfo[4];
	__cpuid(CPUInfo, 1);
	features = (sljit_u32)CPUInfo[3];


	cpu_has_cmov = (features >> 15) & 0x1;
}

static sljit_s32 emit_mov(struct sljit_compiler *compiler, sljit_s32 dst, sljit_sw dstw, sljit_s32 src, sljit_sw srcw);

// 0x00000001412E9730
static sljit_s32 emit_mov(struct sljit_compiler *compiler, sljit_s32 dst, sljit_sw dstw, sljit_s32 src, sljit_sw srcw)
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

// 0x00000001412E9CC0
sljit_s32 emit_clz(struct sljit_compiler *compiler, sljit_s32 op_flags, sljit_s32 dst, sljit_sw dstw, sljit_s32 src, sljit_sw srcw)
{
	sljit_u8* inst;
	sljit_s32 dst_r;

	SLJIT_UNUSED_ARG(op_flags);

	if (SLJIT_UNLIKELY(src & SLJIT_IMM)) {
		EMIT_MOV(compiler, TMP_REG1, 0, SLJIT_IMM, srcw);
		src = TMP_REG1;
		srcw = 0;
	}

	if (cpu_has_cmov == -1)
		get_cpu_features();

	dst_r = FAST_IS_REG(dst) ? dst : TMP_REG1;

	inst = emit_x86_instruction(compiler, 2, dst_r, 0, src, srcw);
	FAIL_IF(!inst);
	*inst++ = GROUP_0F;
	*inst = BSR_r_rm;

	if (cpu_has_cmov) {
		EMIT_MOV(compiler, TMP_REG2, 0, SLJIT_IMM, !(op_flags & SLJIT_I32_OP) ? (64 + 63) : (32 + 31));

		inst = emit_x86_instruction(compiler, 2, dst_r, 0, TMP_REG2, 0);
		FAIL_IF(!inst);
		*inst++ = GROUP_0F;
		*inst = CMOVE_r_rm;
	}
	else
		FAIL_IF(sub_00000001412E8180(compiler, SLJIT_EQUAL, dst_r, SLJIT_IMM, !(op_flags & SLJIT_I32_OP) ? (64 + 63) : (32 + 31)));

	inst = emit_x86_instruction(compiler, 1 | EX86_BIN_INS, SLJIT_IMM, !(op_flags & SLJIT_I32_OP) ? 63 : 31, dst_r, 0);

	FAIL_IF(!inst);
	*(inst + 1) |= XOR;

	if (dst & SLJIT_MEM)
		EMIT_MOV(compiler, dst, dstw, TMP_REG1, 0);
	return SLJIT_SUCCESS;
}
