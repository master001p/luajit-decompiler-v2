static constexpr uint16_t BC_OP_JMP_BIAS = 0x8000;

enum BC_OP {
	BC_OP_ISLT, // if A<VAR> < D<VAR> then JMP
	BC_OP_ISGE, // if not (A<VAR> < D<VAR>) then JMP
	BC_OP_ISLE, // if A<VAR> <= D<VAR> then JMP
	BC_OP_ISGT, // if not (A<VAR> <= D<VAR>) then JMP
	BC_OP_ISEQV, // if A<VAR> == D<VAR> then JMP
	BC_OP_ISNEV, // if A<VAR> ~= D<VAR> then JMP
	BC_OP_ISEQS, // if A<VAR> == D<STR> then JMP
	BC_OP_ISNES, // if A<VAR> ~= D<STR> then JMP
	BC_OP_ISEQN, // if A<VAR> == D<NUM> then JMP
	BC_OP_ISNEN, // if A<VAR> ~= D<NUM> then JMP
	BC_OP_ISEQP, // if A<VAR> == D<PRI> then JMP
	BC_OP_ISNEP, // if A<VAR> ~= D<PRI> then JMP
	BC_OP_ISTC, // if D<VAR> then A<DST> = D and JMP
	BC_OP_ISFC, // if not D<VAR> then A<DST> = D and JMP
	BC_OP_IST, // if D<VAR> then JMP
	BC_OP_ISF, // if not D<VAR> then JMP
	BC_OP_ISTYPE, // unsupported
	BC_OP_ISNUM, // unsupported
	BC_OP_MOV, // A<DST> = D<VAR>
	BC_OP_NOT, // A<DST> = not D<VAR>
	BC_OP_UNM, // A<DST> = -D<VAR>
	BC_OP_LEN, // A<DST> = #D<VAR>
	BC_OP_ADDVN, // A<DST> = B<VAR> + C<NUM>
	BC_OP_SUBVN, // A<DST> = B<VAR> - C<NUM>
	BC_OP_MULVN, // A<DST> = B<VAR> * C<NUM>
	BC_OP_DIVVN, // A<DST> = B<VAR> / C<NUM>
	BC_OP_MODVN, // A<DST> = B<VAR> % C<NUM>
	BC_OP_ADDNV, // A<DST> = C<NUM> + B<VAR>
	BC_OP_SUBNV, // A<DST> = C<NUM> - B<VAR>
	BC_OP_MULNV, // A<DST> = C<NUM> * B<VAR>
	BC_OP_DIVNV, // A<DST> = C<NUM> / B<VAR>
	BC_OP_MODNV, // A<DST> = C<NUM> % B<VAR>
	BC_OP_ADDVV, // A<DST> = B<VAR> + C<VAR>
	BC_OP_SUBVV, // A<DST> = B<VAR> - C<VAR>
	BC_OP_MULVV, // A<DST> = B<VAR> * C<VAR>
	BC_OP_DIVVV, // A<DST> = B<VAR> / C<VAR>
	BC_OP_MODVV, // A<DST> = B<VAR> % C<VAR>
	BC_OP_POW, // A<DST> = B<VAR> ^ C<VAR>
	BC_OP_CAT, // A<DST> = B<RBASE> .. B++ -> C<RBASE>
	BC_OP_KSTR, // A<DST> = D<STR>
	BC_OP_KCDATA, // A<DST> = D<CDATA>
	BC_OP_KSHORT, // A<DST> = D<LITS>
	BC_OP_KNUM, // A<DST> = D<NUM>
	BC_OP_KPRI, // A<DST> = D<PRI>
	BC_OP_KNIL, // A<BASE>, A++ -> D<BASE> = nil
	BC_OP_UGET, // A<DST> = D<UV>
	BC_OP_USETV, // A<UV> = D<VAR>
	BC_OP_USETS, // A<UV> = D<STR>
	BC_OP_USETN, // A<UV> = D<NUM>
	BC_OP_USETP, // A<UV> = D<PRI>
	BC_OP_UCLO, // upvalue close for A<RBASE>, A++ -> framesize; goto D<JUMP>
	BC_OP_FNEW, // A<DST> = D<FUNC>
	BC_OP_TNEW, // A<DST> = {}
	BC_OP_TDUP, // A<DST> = D<TAB>
	BC_OP_GGET, // A<DST> = _G.D<STR>
	BC_OP_GSET, // _G.D<STR> = A<VAR>
	BC_OP_TGETV, // A<DST> = B<VAR>[C<VAR>]
	BC_OP_TGETS, // A<DST> = B<VAR>[C<STR>]
	BC_OP_TGETB, // A<DST> = B<VAR>[C<LIT>]
	BC_OP_TGETR, // unsupported
	BC_OP_TSETV, // B<VAR>[C<VAR>] = A<VAR>
	BC_OP_TSETS, // B<VAR>[C<STR>] = A<VAR>
	BC_OP_TSETB, // B<VAR>[C<LIT>] = A<VAR>
	BC_OP_TSETM, // A-1<BASE>[D&0xFFFFFFFF<NUM>] <- A (<- multres)
	BC_OP_TSETR, // unsupported
	BC_OP_CALLM, // if B<LIT> == 0 then A<BASE> (<- multres) <- A(A+FR2?2:1, A++ -> for C<LIT>, A++ (<- multres)) else A, A++ -> for B-1 = A(A+FR2?2:1, A++ -> for C, A++ (<- multres))
	BC_OP_CALL, // if B<LIT> == 0 then A<BASE> (<- multres) <- A(A+FR2?2:1, A++ -> for C-1<LIT>) else A, A++ -> for B-1 = A(A+FR2?2:1, A++ -> for C-1)
	BC_OP_CALLMT, // return A<BASE>(A+FR2?2:1, A++ -> for D<LIT>, A++ (<- multres))
	BC_OP_CALLT, // return A<BASE>(A+FR2?2:1, A++ -> for D-1<LIT>)
	BC_OP_ITERC, // for A<BASE>, A++ -> for B-1<LIT> in A-3, A-2, A-1 do
	BC_OP_ITERN, // for A<BASE>, A++ -> for B-1<LIT> in A-3, A-2, A-1 do
	BC_OP_VARG, // if B<LIT> == 0 then A<BASE> (<- multres) <- ... else A, A++ -> for B-1 = ...
	BC_OP_ISNEXT, // goto ITERN at D<JUMP>
	BC_OP_RETM, // return A<BASE>, A++ -> for D<LIT>, A++ (<- multres)
	BC_OP_RET, // return A<RBASE>, A++ -> for D-1<LIT>
	BC_OP_RET0, // return
	BC_OP_RET1, // return A<RBASE>
	BC_OP_FORI, // for A+3<BASE> = A, A+1, A+2 do; exit at D<JUMP>
	BC_OP_JFORI, // unsupported
	BC_OP_FORL, // end of numeric for loop; start at D<JUMP>
	BC_OP_IFORL, // unsupported
	BC_OP_JFORL, // unsupported
	BC_OP_ITERL, // end of generic for loop; start at D<JUMP>
	BC_OP_IITERL, // unsupported
	BC_OP_JITERL, // unsupported
	BC_OP_LOOP, // if D<JUMP> == 32767 then goto loop else while/repeat loop; exit at D
	BC_OP_ILOOP, // unsupported
	BC_OP_JLOOP, // unsupported
	BC_OP_JMP, // goto D<JUMP> or if true then JMP or goto ITERC at D
	BC_OP_FUNCF, // unsupported
	BC_OP_IFUNCF, // unsupported
	BC_OP_JFUNCF, // unsupported
	BC_OP_FUNCV, // unsupported
	BC_OP_IFUNCV, // unsupported
	BC_OP_JFUNCV, // unsupported
	BC_OP_FUNCC, // unsupported
	BC_OP_FUNCCW, // unsupported
	BC_OP_INVALID
};

struct Instruction {
	BC_OP type;
	uint8_t a = 0;
	uint8_t b = 0;
	uint8_t c = 0;
	uint16_t d = 0;
};

static BC_OP get_op_type(const uint8_t& byte, const uint8_t& version) {
	// UnityFramework's LuaJIT dispatcher has several opcode slots whose
	// handler does not match the stock BC_VERSION_2 opcode at that byte
	// value. All of these were confirmed by dumping the *live* dispatch
	// table via Frida (hooking luaV_execute / sub_11ECA9C, reading
	// *(L+0x10)+0x2E0), decompiling the resulting handler addresses in IDA,
	// AND cross-checking every A/B/C/D operand actually used in Main.lua
	// against each prototype's framesize/nkgc/nuv/nkn -- a register-typed
	// field can never legally exceed framesize-1, a KGC-constant-typed
	// field can never exceed nkgc-1, etc. See Main_LuaJIT还原问题与进展.md
	// for the full methodology.
	//
	//  - byte 0x30 (stock USETN, "A<UV> = D<NUM>") actually dispatches to
	//    the UGET handler ("A<DST> = D<UV>") in this build. Confirmed by
	//    decompilation (`*A = **(upval_container)->value`, a pure upvalue
	//    read) and by data (D always stays within [0, nuv-1]).
	//  - byte 0x36 (stock GGET, AD-form "A<DST> = _ENV[D<STR>]") actually
	//    dispatches to the ABC-form TGETS handler ("A<DST> = B<VAR>[C<STR>]")
	//    in this build. Confirmed by data: the raw two bytes after A do NOT
	//    behave as a single combined D (that would make some Main.lua
	//    instances index KGC constant #1793/#2058 in a 14-entry table); they
	//    behave as two independent fields where the low byte stays within
	//    [0, nkgc-1] and the high byte stays within [0, framesize-1] --
	//    exactly a (C=str-const, B=table-register) pair.
	//  - byte 0x39 (stock TGETS, ABC-form "A<DST> = B<VAR>[C<STR>]") actually
	//    dispatches to the GGET handler ("A<DST> = _ENV[D<STR>]") in this
	//    build -- the mirror image of the previous swap. Confirmed by data:
	//    here the two bytes behave as a single small combined D that always
	//    stays within [0, nkgc-1], with no separate register operand.
	//    (Handler-wise this also lines up with IDA: dispatch[0x39] is a
	//    2-instruction stub that JUMPOUTs into the middle of dispatch[0x36]'s
	//    function body -- i.e. the GGET stub hardcodes the table operand
	//    and jumps into the shared TGETS hash-lookup tail.)
	//  - byte 0x3f (stock TSETM, AD-form "A-1[D<NUM>] <- multres") actually
	//    dispatches to the ABC-form TSETS handler ("B<VAR>[C<STR>] = A",
	//    *not* TSETV as originally suspected) in this build. Confirmed by
	//    data: C repeatedly exceeds framesize-1 (up to 25 in a 14-slot
	//    frame) but always stays within [0, nkgc-1], which is only possible
	//    if C is a KGC string-constant index rather than a register --
	//    i.e. TSETS, not the register-indexed TSETV.
	//  - byte 0x32 (stock UCLO, "close upvalues for A, then goto D<JUMP>")
	//    actually dispatches to the FNEW handler ("A<DST> = D<FUNC>") in
	//    this build, and byte 0x33 (stock FNEW) dispatches to the real UCLO
	//    handler -- the two are swapped. Confirmed two ways: (1) handler
	//    disassembly -- dispatch[0x32] never branches, it calls a
	//    create-closure runtime helper and stores the result into register
	//    A, while dispatch[0x33] computes a classic `id + 4*(D-0x8000)`
	//    biased jump address and branches to it; (2) data -- Main.lua has 9
	//    prototypes (1 main chunk + 8 children) needing exactly 8
	//    closure-creation instructions, and byte 0x32 occurs exactly 8
	//    times, each of whose D value, read via GET_CONSTANT's *reversed*
	//    KGC indexing (constants[size-1-D], the same scheme this VM's KSTR/
	//    GGET/TSETS use), resolves to a distinct, correct child prototype;
	//    byte 0x33 occurs exactly once, with D == BC_OP_JMP_BIAS (a
	//    zero-offset/no-op jump), matching a single natural upvalue-close
	//    point right before the function's final return.
	//  Note the child-prototype index for this build's FNEW is read via the
	//  same reversed KGC scheme as every other constant load here, NOT the
	//  forward BC_KGC_CHILD_BIAS-relative scheme stock LuaJIT uses -- see
	//  the BC_VERSION_2 branch in Ast::build_instructions (ast.cpp).
	//  - bytes 0x04-0x09 (stock ISEQV, ISNEV, ISEQS, ISNES, ISEQN, ISNEN, i.e.
	//    positions 4-9) are cyclically rotated by two slots within that same
	//    6-entry block: byte 4 dispatches to the real ISEQS handler (compares
	//    A against a KGC *string* constant via the same self+8*~D addressing
	//    KSTR/GGET use), byte 5 to ISNES, byte 6 to ISEQN (compares against a
	//    *number* constant), byte 7 to ISNEN, byte 8 to the real ISEQV
	//    (compares A against D as two plain *registers*, matching ISLT/ISGE/
	//    etc.'s shape), and byte 9 to ISNEV. Confirmed purely by handler
	//    disassembly -- e.g. dispatch[0x08]/[0x09] read both operands as
	//    `*(base+8*reg)` with no string/number-constant addressing at all
	//    (var-vs-var), while dispatch[0x04]/[0x05] read one operand via the
	//    KGC string-constant scheme, and dispatch[0x06]/[0x07] via the KNUM
	//    number-constant array -- there being no crash/bounds evidence
	//    needed since none of the operands here are register-typed.
	if (version == Bytecode::BC_VERSION_2 && byte == BC_OP_ISEQV) return BC_OP_ISEQS;
	if (version == Bytecode::BC_VERSION_2 && byte == BC_OP_ISNEV) return BC_OP_ISNES;
	if (version == Bytecode::BC_VERSION_2 && byte == BC_OP_ISEQS) return BC_OP_ISEQN;
	if (version == Bytecode::BC_VERSION_2 && byte == BC_OP_ISNES) return BC_OP_ISNEN;
	if (version == Bytecode::BC_VERSION_2 && byte == BC_OP_ISEQN) return BC_OP_ISEQV;
	if (version == Bytecode::BC_VERSION_2 && byte == BC_OP_ISNEN) return BC_OP_ISNEV;
	if (version == Bytecode::BC_VERSION_2 && byte == BC_OP_USETN) return BC_OP_UGET;
	// byte 0x2f (stock USETS, "A<UV> = D<STR>") actually dispatches to a
	// USETP handler ("A<UV> = D<PRI>"): it writes `~(D<<47)` (KPRI's
	// primitive-tag encoding, not a string-constant fetch) into the target
	// upvalue via the same upvalue-container addressing UGET/USETN use.
	if (version == Bytecode::BC_VERSION_2 && byte == BC_OP_USETS) return BC_OP_USETP;
	if (version == Bytecode::BC_VERSION_2 && byte == BC_OP_GGET) return BC_OP_TGETS;
	if (version == Bytecode::BC_VERSION_2 && byte == BC_OP_TGETS) return BC_OP_GGET;
	// byte 0x37 (stock GSET, "_ENV[D<STR>] = A") actually dispatches to a
	// TGETB-shaped handler: it reads a table from a register, then indexes
	// its *array part* directly with a raw integer (bounds-checked against
	// the table's array size, no hash lookup at all) and writes the result
	// into a register -- a table GET by literal index, not a global SET.
	if (version == Bytecode::BC_VERSION_2 && byte == BC_OP_GSET) return BC_OP_TGETB;
	// byte 0x3c (stock TSETV, ABC-form "B[C]=A") actually dispatches to a
	// TSETM-shaped handler: a loop that copies a whole run of consecutive
	// stack values into a table's array part (growing it via a runtime
	// helper if needed), which is exactly TSETM's "spread multres into
	// table" semantic, not a single-value ABC set. Its counterpart, byte
	// 0x3f (stock TSETM), was already found above to dispatch to TSETS
	// instead -- i.e. TSETV and TSETM's raw bytes hold TSETM and TSETS
	// respectively in this build, not TSETV and TSETM. get_op_type()
	// returning TSETM here also fixes the instruction *parsing* format for
	// free: TSETM is AD-form (unlike TSETV), so is_op_abc_format() now
	// correctly reads its 2 trailing bytes as a combined D instead of
	// splitting them into C/B.
	if (version == Bytecode::BC_VERSION_2 && byte == BC_OP_TSETV) return BC_OP_TSETM;
	if (version == Bytecode::BC_VERSION_2 && byte == BC_OP_TSETM) return BC_OP_TSETS;
	// byte 0x3e (stock TSETB, "B[C<LIT>]=A") actually dispatches to the real
	// TSETV handler: it dereferences C as a register (`*(base+8*C)`), tries
	// an integer-tagged array-index fast path, and falls back to a full
	// hash-based NEWINDEX for any other key type -- i.e. a genuine
	// register-indexed set, not a literal one. This is the TSETV that bytes
	// 0x3c/0x3f turned out not to be (see above). Confirmed by real data:
	// e.g. LoginCtrl.lua builds a `messages[MessageName.X] = {...}` map via
	// a sequence of these instructions that all share the same literal C
	// (so decoding it as TSETB collapses every entry onto the same key);
	// treating C as a register instead recovers the intended per-entry key.
	if (version == Bytecode::BC_VERSION_2 && byte == BC_OP_TSETB) return BC_OP_TSETV;
	// byte 0x31 (stock USETP, "A<UV> = D<PRI>") actually dispatches to a
	// second USETV-shaped handler: it writes a fully dereferenced register
	// value (`*(base+8*D)`) into the upvalue container (same addressing as
	// the real byte-0x2e USETV), plus an extra GC write-barrier check before
	// the store. Real USETP would encode D directly as a 0/1/2 primitive tag
	// with no register dereference and no barrier at all -- neither matches
	// here. Decompiling it exactly like USETV is correct for source-level
	// purposes; the write barrier is a runtime-only concern. (Byte 0x2e
	// presumably covers the case the compiler can prove needs no barrier.)
	if (version == Bytecode::BC_VERSION_2 && byte == BC_OP_USETP) return BC_OP_USETV;
	if (version == Bytecode::BC_VERSION_2 && byte == BC_OP_UCLO) return BC_OP_FNEW;
	if (version == Bytecode::BC_VERSION_2 && byte == BC_OP_FNEW) return BC_OP_UCLO;
	return (BC_OP)(version == Bytecode::BC_VERSION_1 && byte >= BC_OP_ISTYPE ? (byte >= BC_OP_TGETR - 2 ? (byte >= BC_OP_TSETR - 3 ? byte + 4 : byte + 3) : byte + 2) : byte);
}

static bool is_op_abc_format(const BC_OP& instruction) {
	switch (instruction) {
	case BC_OP_ADDVN:
	case BC_OP_SUBVN:
	case BC_OP_MULVN:
	case BC_OP_DIVVN:
	case BC_OP_MODVN:
	case BC_OP_ADDNV:
	case BC_OP_SUBNV:
	case BC_OP_MULNV:
	case BC_OP_DIVNV:
	case BC_OP_MODNV:
	case BC_OP_ADDVV:
	case BC_OP_SUBVV:
	case BC_OP_MULVV:
	case BC_OP_DIVVV:
	case BC_OP_MODVV:
	case BC_OP_POW:
	case BC_OP_CAT:
	case BC_OP_TGETV:
	case BC_OP_TGETS:
	case BC_OP_TGETB:
	case BC_OP_TGETR:
	case BC_OP_TSETV:
	case BC_OP_TSETS:
	case BC_OP_TSETB:
	case BC_OP_TSETR:
	case BC_OP_CALLM:
	case BC_OP_CALL:
	case BC_OP_ITERC:
	case BC_OP_ITERN:
	case BC_OP_VARG:
		return true;
	}

	return false;
}
