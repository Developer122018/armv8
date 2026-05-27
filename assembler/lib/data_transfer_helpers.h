#pragma once

// These function make the appropriate instruction given the key parts

// Make a load literal instruction
static uint32_t mk_load_literal(int sf, int32_t simm19, int rt);

// Make the base of a single data transfer instruction
static uint32_t sdt_base(int sf, int U, int L);

// Make an unsigned immediate offset sdt instruction
static uint32_t mk_sdt_unsigned(int sf, int L, uint32_t imm12, int xn, int rt);

// Make a register offset sdt instruction
static uint32_t mk_sdt_reg_offset(int sf, int L, int xm, int xn, int rt);

// Make a pre/post indexed sdt instruction
static uint32_t mk_sdt_prepost(int sf, int L, int32_t simm9, int I, int xn, int rt);