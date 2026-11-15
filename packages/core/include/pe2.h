/* What every unit includes first (`#include <core/pe2.h>`), from core, which a package names in its dependencies: how
 * a source says what the editor sets on its package and what the build answers it.
 *
 * A source declares what it is given - its slots (PE2_BIND), which a project fills with other assets, and its options
 * (PE2_OPTION_DEF), which a project sets - and reads them where it needs them (PE2_VALUE, PE2_OPTION). It declares them
 * in one of its units, the order they are written being the order the editor shows them in. The build reads a source
 * twice: a first pass, with PE2_FIRST_PASS defined, leaves the live code with every other macro expanded and the reads
 * below as written; the build answers each, and the second pass compiles with the answers (`pe2_options.h`,
 * `pe2_values.h`, which these macros include).
 *
 * What these macros take is either the package system's own - it reads them, so what it defines always exists, and
 * is listed here - or an extension's: a kind of asset, and what can be read of one, are what the extension that
 * registers it declares. The build names what there is when a source names what there is not.
 *
 * A read names its answer by its arguments, joined by `$` (`PE2_VALUE(x, k, v)` is `pe2_value$x$k$v`), so that no two
 * reads come to one name: no argument holds a `$`. Clang reports a `$` in a name as an extension where it reads one; it
 * is silenced here, and only here. A read takes at most 32 arguments. */
#ifndef PE2_H
#define PE2_H

/* What core gives a package beside the macros: its types and helpers. */
#include "common.h"

#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdollar-in-identifier-extension"
#endif

/* A name of its arguments, joined by `$`: up to 32, the first a name. All are pasted in one replacement, left to
 * right, so that no part of the name is expanded on the way (`pe2_option$LEVELS` is a macro of its own) and what is
 * pasted onto always starts with a letter (a number pasted first would make a token that is none, `0$`). */
#define PE2_EXPAND(x) x
#define PE2_JOIN(...) PE2_JOIN_N(PE2_COUNT(__VA_ARGS__), __VA_ARGS__)
#define PE2_JOIN_N(n, ...) PE2_JOIN_N_(n, __VA_ARGS__)
#define PE2_JOIN_N_(n, ...) PE2_EXPAND(PE2_JOIN_##n(__VA_ARGS__))
#define PE2_COUNT(...) PE2_EXPAND(PE2_COUNT_(__VA_ARGS__, 32, 31, 30, 29, 28, 27, 26, 25, 24, 23, 22, 21, 20, 19, 18, 17, 16, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0))
#define PE2_COUNT_(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12, _13, _14, _15, _16, _17, _18, _19, _20, _21, _22, _23, _24, _25, _26, _27, _28, _29, _30, _31, _32, n, ...) n
#define PE2_JOIN_1(a1) a1
#define PE2_JOIN_2(a1, a2) a1##$##a2
#define PE2_JOIN_3(a1, a2, a3) a1##$##a2##$##a3
#define PE2_JOIN_4(a1, a2, a3, a4) a1##$##a2##$##a3##$##a4
#define PE2_JOIN_5(a1, a2, a3, a4, a5) a1##$##a2##$##a3##$##a4##$##a5
#define PE2_JOIN_6(a1, a2, a3, a4, a5, a6) a1##$##a2##$##a3##$##a4##$##a5##$##a6
#define PE2_JOIN_7(a1, a2, a3, a4, a5, a6, a7) a1##$##a2##$##a3##$##a4##$##a5##$##a6##$##a7
#define PE2_JOIN_8(a1, a2, a3, a4, a5, a6, a7, a8) a1##$##a2##$##a3##$##a4##$##a5##$##a6##$##a7##$##a8
#define PE2_JOIN_9(a1, a2, a3, a4, a5, a6, a7, a8, a9) a1##$##a2##$##a3##$##a4##$##a5##$##a6##$##a7##$##a8##$##a9
#define PE2_JOIN_10(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10) a1##$##a2##$##a3##$##a4##$##a5##$##a6##$##a7##$##a8##$##a9##$##a10
#define PE2_JOIN_11(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11) a1##$##a2##$##a3##$##a4##$##a5##$##a6##$##a7##$##a8##$##a9##$##a10##$##a11
#define PE2_JOIN_12(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12) a1##$##a2##$##a3##$##a4##$##a5##$##a6##$##a7##$##a8##$##a9##$##a10##$##a11##$##a12
#define PE2_JOIN_13(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13) a1##$##a2##$##a3##$##a4##$##a5##$##a6##$##a7##$##a8##$##a9##$##a10##$##a11##$##a12##$##a13
#define PE2_JOIN_14(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14) a1##$##a2##$##a3##$##a4##$##a5##$##a6##$##a7##$##a8##$##a9##$##a10##$##a11##$##a12##$##a13##$##a14
#define PE2_JOIN_15(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15) a1##$##a2##$##a3##$##a4##$##a5##$##a6##$##a7##$##a8##$##a9##$##a10##$##a11##$##a12##$##a13##$##a14##$##a15
#define PE2_JOIN_16(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16) a1##$##a2##$##a3##$##a4##$##a5##$##a6##$##a7##$##a8##$##a9##$##a10##$##a11##$##a12##$##a13##$##a14##$##a15##$##a16
#define PE2_JOIN_17(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17) a1##$##a2##$##a3##$##a4##$##a5##$##a6##$##a7##$##a8##$##a9##$##a10##$##a11##$##a12##$##a13##$##a14##$##a15##$##a16##$##a17
#define PE2_JOIN_18(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18) a1##$##a2##$##a3##$##a4##$##a5##$##a6##$##a7##$##a8##$##a9##$##a10##$##a11##$##a12##$##a13##$##a14##$##a15##$##a16##$##a17##$##a18
#define PE2_JOIN_19(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19) a1##$##a2##$##a3##$##a4##$##a5##$##a6##$##a7##$##a8##$##a9##$##a10##$##a11##$##a12##$##a13##$##a14##$##a15##$##a16##$##a17##$##a18##$##a19
#define PE2_JOIN_20(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20) a1##$##a2##$##a3##$##a4##$##a5##$##a6##$##a7##$##a8##$##a9##$##a10##$##a11##$##a12##$##a13##$##a14##$##a15##$##a16##$##a17##$##a18##$##a19##$##a20
#define PE2_JOIN_21(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21) a1##$##a2##$##a3##$##a4##$##a5##$##a6##$##a7##$##a8##$##a9##$##a10##$##a11##$##a12##$##a13##$##a14##$##a15##$##a16##$##a17##$##a18##$##a19##$##a20##$##a21
#define PE2_JOIN_22(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22) a1##$##a2##$##a3##$##a4##$##a5##$##a6##$##a7##$##a8##$##a9##$##a10##$##a11##$##a12##$##a13##$##a14##$##a15##$##a16##$##a17##$##a18##$##a19##$##a20##$##a21##$##a22
#define PE2_JOIN_23(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23) a1##$##a2##$##a3##$##a4##$##a5##$##a6##$##a7##$##a8##$##a9##$##a10##$##a11##$##a12##$##a13##$##a14##$##a15##$##a16##$##a17##$##a18##$##a19##$##a20##$##a21##$##a22##$##a23
#define PE2_JOIN_24(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24) a1##$##a2##$##a3##$##a4##$##a5##$##a6##$##a7##$##a8##$##a9##$##a10##$##a11##$##a12##$##a13##$##a14##$##a15##$##a16##$##a17##$##a18##$##a19##$##a20##$##a21##$##a22##$##a23##$##a24
#define PE2_JOIN_25(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25) a1##$##a2##$##a3##$##a4##$##a5##$##a6##$##a7##$##a8##$##a9##$##a10##$##a11##$##a12##$##a13##$##a14##$##a15##$##a16##$##a17##$##a18##$##a19##$##a20##$##a21##$##a22##$##a23##$##a24##$##a25
#define PE2_JOIN_26(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26) a1##$##a2##$##a3##$##a4##$##a5##$##a6##$##a7##$##a8##$##a9##$##a10##$##a11##$##a12##$##a13##$##a14##$##a15##$##a16##$##a17##$##a18##$##a19##$##a20##$##a21##$##a22##$##a23##$##a24##$##a25##$##a26
#define PE2_JOIN_27(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27) a1##$##a2##$##a3##$##a4##$##a5##$##a6##$##a7##$##a8##$##a9##$##a10##$##a11##$##a12##$##a13##$##a14##$##a15##$##a16##$##a17##$##a18##$##a19##$##a20##$##a21##$##a22##$##a23##$##a24##$##a25##$##a26##$##a27
#define PE2_JOIN_28(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28) a1##$##a2##$##a3##$##a4##$##a5##$##a6##$##a7##$##a8##$##a9##$##a10##$##a11##$##a12##$##a13##$##a14##$##a15##$##a16##$##a17##$##a18##$##a19##$##a20##$##a21##$##a22##$##a23##$##a24##$##a25##$##a26##$##a27##$##a28
#define PE2_JOIN_29(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29) a1##$##a2##$##a3##$##a4##$##a5##$##a6##$##a7##$##a8##$##a9##$##a10##$##a11##$##a12##$##a13##$##a14##$##a15##$##a16##$##a17##$##a18##$##a19##$##a20##$##a21##$##a22##$##a23##$##a24##$##a25##$##a26##$##a27##$##a28##$##a29
#define PE2_JOIN_30(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30) a1##$##a2##$##a3##$##a4##$##a5##$##a6##$##a7##$##a8##$##a9##$##a10##$##a11##$##a12##$##a13##$##a14##$##a15##$##a16##$##a17##$##a18##$##a19##$##a20##$##a21##$##a22##$##a23##$##a24##$##a25##$##a26##$##a27##$##a28##$##a29##$##a30
#define PE2_JOIN_31(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31) a1##$##a2##$##a3##$##a4##$##a5##$##a6##$##a7##$##a8##$##a9##$##a10##$##a11##$##a12##$##a13##$##a14##$##a15##$##a16##$##a17##$##a18##$##a19##$##a20##$##a21##$##a22##$##a23##$##a24##$##a25##$##a26##$##a27##$##a28##$##a29##$##a30##$##a31
#define PE2_JOIN_32(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25, a26, a27, a28, a29, a30, a31, a32) a1##$##a2##$##a3##$##a4##$##a5##$##a6##$##a7##$##a8##$##a9##$##a10##$##a11##$##a12##$##a13##$##a14##$##a15##$##a16##$##a17##$##a18##$##a19##$##a20##$##a21##$##a22##$##a23##$##a24##$##a25##$##a26##$##a27##$##a28##$##a29##$##a30##$##a31##$##a32

/* PE2_EDITOR_LABEL("Section"): what is declared after it is shown under that label in the editor, to the next label;
 * "" ends it. */
#define PE2_EDITOR_LABEL(label)

/* PE2_TYPE(name): registers the typedef before it with the build, so that an option can be of that type. It declares
 * nothing of a package, so a header may register one, and what includes the header can use the type too.
 *
 * Registered types (the package system's):
 *   alias      of an integer primitive
 *   struct     fields of integer primitives, registered types, or fixed arrays of either; one to a declaration
 * Integer primitives:
 *   core's     s8 to u64, i8 to i64, byte, the Q types
 *   C's        char, short, int, long, long long, signed or unsigned, at the target's size */
#define PE2_TYPE(name)

/* PE2_OPTION_DEF(NAME, type[, default]): a value a project sets on the package, in place of a constant its author would
 * write: its default is the value the author had, written as C writes a value of its type; one without a default has
 * to be set.
 *
 * Option types (the package system's):
 *   int, bool, string
 *   enum       its members after it
 *   an integer primitive, or a type registered with PE2_TYPE
 *   type[n]    a fixed array of one of those two
 *   type[]     a dynamic array, as long as what it holds
 *
 * PE2_OPTION(NAME) reads it whole; PE2_OPTION_AT(NAME, step, ...) one value within it, a step at a time;
 * PE2_OPTION_COUNT(NAME) how many it holds; PE2_OPTION_IS(NAME, member) whether it is that member. */
#define PE2_OPTION_DEF(...)
#define PE2_OPTION(name) PE2_JOIN(pe2_option, name)
#define PE2_OPTION_AT(...) PE2_JOIN(pe2_option, __VA_ARGS__)
#define PE2_OPTION_COUNT(name) PE2_JOIN(pe2_option_count, name)
#define PE2_OPTION_IS(name, member) PE2_JOIN(pe2_option_is, name, member)

/* PE2_CONFIG(key), PE2_CONFIG_IS(key, value): what the build in use is, by a key, as text; and whether it is that
 * value.
 *
 * Keys (the package system's):
 *   name       the configuration's
 *   release    the release it builds
 *   target     the target it builds for */
#define PE2_CONFIG(key) PE2_JOIN(pe2_config, key)
#define PE2_CONFIG_IS(key, value) PE2_JOIN(pe2_config_is, key, value)

#ifdef PE2_LANGUAGE_SERVER
#include "pe2_server.h"
#else
#include "pe2_options.h"
#endif

/* PE2_BIND_SELF(slot): a slot holding a file that has to be one holding this package. A package cannot know what holds
 * it, as several may; the build answers it, and the source is held to the answer. */
#define PE2_BIND_SELF(binding)                \
    PE2_BIND(self, package, self, hidden)     \
    PE2_BIND(binding, file)                   \
    STATIC_ASSERT(PE2_QUERY(binding, contains, self), binding##_holds_this_package);

#ifndef PE2_FIRST_PASS

/* PE2_BIND(slot, kind[, attribute...]): a slot of the package, named in the code's own words, holding an asset of the
 * kind the code reads - a kind an extension registers; the project fills it with a reference, `uid://<uid>[/<path>]`:
 * an asset, and the output of it read. After its kind, what else it is. What is wrong with what fills it is said here,
 * when the source is compiled.
 *
 * Attributes (the package system's):
 *   self       filled with the package being built, where the project fills it with nothing
 *   hidden     kept out of the editor */
#define PE2_BIND(binding, ...) PE2_JOIN(pe2_bind, binding)

/* PE2_VALUE(slot[, key, value...][, _part, part...]): what a slot holds, as the target's language writes it, read from
 * the asset the slot's reference names. After the slot, how it is written: keys with their values, in pairs; then, from
 * the first argument starting with `_`, the part of it read, a step at a time - a step reaching another asset reads on
 * in that one. What cannot be read is said here, when the source is compiled.
 *
 * A read adds to the slot's reference: its pairs to the query, its parts to the fragment -
 * PE2_VALUE(slot, key, value, _part, part) reads `<the slot's reference>?key=value#part/part`.
 *
 * Keys (the package system's):
 *   derive     what is written of the part read, of what its kind's tokenizer derives; none, all of it
 * Other keys, and the parts: the extension's whose kind of asset is read, which declares them. */
#define PE2_VALUE(...) PE2_JOIN(pe2_value, __VA_ARGS__)

/* PE2_QUERY(slot, question[, argument...]): a question the build answers of what slots hold, 1 or 0, which a source
 * can hold itself to.
 *
 * Questions (the package system's):
 *   contains   whether what the first slot holds names, anywhere in it, what the second does */
#define PE2_QUERY(...) PE2_JOIN(pe2_query, __VA_ARGS__)

#ifndef PE2_LANGUAGE_SERVER
#include "pe2_values.h"
#endif

#endif

#if defined(__clang__)
#pragma clang diagnostic pop
#endif

#endif
