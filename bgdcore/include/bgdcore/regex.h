/*
 *  Copyright (C) SplinterGU (Fenix/BennuGD) (Since 2006)
 *  Copyright (C) 2002-2006 Fenix Team (Fenix)
 *  Copyright (C) 1999-2002 José Luis Cebrián Pagüe (Fenix)
 *
 *  This file is part of Bennu Game Development
 *
 *  This software is provided 'as-is', without any express or implied
 *  warranty. In no event will the authors be held liable for any damages
 *  arising from the use of this software.
 *
 *  Permission is granted to anyone to use this software for any purpose,
 *  including commercial applications, and to alter it and redistribute it
 *  freely, subject to the following restrictions:
 *
 *     1. The origin of this software must not be misrepresented; you must not
 *     claim that you wrote the original software. If you use this software
 *     in a product, an acknowledgment in the product documentation would be
 *     appreciated but is not required.
 *
 *     2. Altered source versions must be plainly marked as such, and must not be
 *     misrepresented as being the original software.
 *
 *     3. This notice may not be removed or altered from any source
 *     distribution.
 *
 */

#ifndef BGDCORE_REGEX_H
#define BGDCORE_REGEX_H

/*
 * libbgdcore - expresiones regulares (GNU regex, el mismo motor que usa REGEX() de BGD2).
 * TODOS los nombres llevan prefijo bgc_ / BGC_ para no chocar con <regex.h> del sistema (regcomp, regexec,
 * REG_EXTENDED...). Es decir: bgc_re_compile_pattern(), bgc_re_search(), BGC_RE_SYNTAX_POSIX_EXTENDED, etc.
 */
#include <stddef.h>
#include <sys/types.h>
#include <bgdcore/export.h>

BGC_BEGIN_DECLS

/* POSIX says that <sys/types.h> must be included (by the caller) before
   <regex.h>.  */

#ifdef VMS
/* VMS doesn't have `size_t' in <sys/types.h>, even though POSIX says it
   should be there.  */
#include <stddef.h>
#endif


/* The following bits are used to determine the regexp syntax we
   recognize.  The set/not-set meanings are chosen so that Emacs syntax
   remains the value 0.  The bits are given in alphabetical order, and
   the definitions shifted by one from the previous bit; thus, when we
   add or remove a bit, only one other definition need change.  */
typedef unsigned bgc_reg_syntax_t;

/* If this bit is not set, then \ inside a bracket expression is literal.
   If set, then such a \ quotes the following character.  */
#define BGC_RE_BACKSLASH_ESCAPE_IN_LISTS (1)

/* If this bit is not set, then + and ? are operators, and \+ and \? are
     literals.
   If set, then \+ and \? are operators and + and ? are literals.  */
#define BGC_RE_BK_PLUS_QM (BGC_RE_BACKSLASH_ESCAPE_IN_LISTS << 1)

/* If this bit is set, then character classes are supported.  They are:
     [:alpha:], [:upper:], [:lower:],  [:digit:], [:alnum:], [:xdigit:],
     [:space:], [:print:], [:punct:], [:graph:], and [:cntrl:].
   If not set, then character classes are not supported.  */
#define BGC_RE_CHAR_CLASSES (BGC_RE_BK_PLUS_QM << 1)

/* If this bit is set, then ^ and $ are always anchors (outside bracket
     expressions, of course).
   If this bit is not set, then it depends:
        ^  is an anchor if it is at the beginning of a regular
           expression or after an open-group or an alternation operator;
        $  is an anchor if it is at the end of a regular expression, or
           before a close-group or an alternation operator.

   This bit could be (re)combined with BGC_RE_CONTEXT_INDEP_OPS, because
   POSIX draft 11.2 says that * etc. in leading positions is undefined.
   We already implemented a previous draft which made those constructs
   invalid, though, so we haven't changed the code back.  */
#define BGC_RE_CONTEXT_INDEP_ANCHORS (BGC_RE_CHAR_CLASSES << 1)

/* If this bit is set, then special characters are always special
     regardless of where they are in the pattern.
   If this bit is not set, then special characters are special only in
     some contexts; otherwise they are ordinary.  Specifically,
     * + ? and intervals are only special when not after the beginning,
     open-group, or alternation operator.  */
#define BGC_RE_CONTEXT_INDEP_OPS (BGC_RE_CONTEXT_INDEP_ANCHORS << 1)

/* If this bit is set, then *, +, ?, and { cannot be first in an re or
     immediately after an alternation or begin-group operator.  */
#define BGC_RE_CONTEXT_INVALID_OPS (BGC_RE_CONTEXT_INDEP_OPS << 1)

/* If this bit is set, then . matches newline.
   If not set, then it doesn't.  */
#define BGC_RE_DOT_NEWLINE (BGC_RE_CONTEXT_INVALID_OPS << 1)

/* If this bit is set, then . doesn't match NUL.
   If not set, then it does.  */
#define BGC_RE_DOT_NOT_NULL (BGC_RE_DOT_NEWLINE << 1)

/* If this bit is set, nonmatching lists [^...] do not match newline.
   If not set, they do.  */
#define BGC_RE_HAT_LISTS_NOT_NEWLINE (BGC_RE_DOT_NOT_NULL << 1)

/* If this bit is set, either \{...\} or {...} defines an
     interval, depending on BGC_RE_NO_BK_BRACES.
   If not set, \{, \}, {, and } are literals.  */
#define BGC_RE_INTERVALS (BGC_RE_HAT_LISTS_NOT_NEWLINE << 1)

/* If this bit is set, +, ? and | aren't recognized as operators.
   If not set, they are.  */
#define BGC_RE_LIMITED_OPS (BGC_RE_INTERVALS << 1)

/* If this bit is set, newline is an alternation operator.
   If not set, newline is literal.  */
#define BGC_RE_NEWLINE_ALT (BGC_RE_LIMITED_OPS << 1)

/* If this bit is set, then `{...}' defines an interval, and \{ and \}
     are literals.
  If not set, then `\{...\}' defines an interval.  */
#define BGC_RE_NO_BK_BRACES (BGC_RE_NEWLINE_ALT << 1)

/* If this bit is set, (...) defines a group, and \( and \) are literals.
   If not set, \(...\) defines a group, and ( and ) are literals.  */
#define BGC_RE_NO_BK_PARENS (BGC_RE_NO_BK_BRACES << 1)

/* If this bit is set, then \<digit> matches <digit>.
   If not set, then \<digit> is a back-reference.  */
#define BGC_RE_NO_BK_REFS (BGC_RE_NO_BK_PARENS << 1)

/* If this bit is set, then | is an alternation operator, and \| is literal.
   If not set, then \| is an alternation operator, and | is literal.  */
#define BGC_RE_NO_BK_VBAR (BGC_RE_NO_BK_REFS << 1)

/* If this bit is set, then an ending range point collating higher
     than the starting range point, as in [z-a], is invalid.
   If not set, then when ending range point collates higher than the
     starting range point, the range is ignored.  */
#define BGC_RE_NO_EMPTY_RANGES (BGC_RE_NO_BK_VBAR << 1)

/* If this bit is set, then an unmatched ) is ordinary.
   If not set, then an unmatched ) is invalid.  */
#define BGC_RE_UNMATCHED_RIGHT_PAREN_ORD (BGC_RE_NO_EMPTY_RANGES << 1)

/* Bits de glibc que el regex.c original no tenia (mismos valores; ver /usr/include/regex.h): */
#define BGC_RE_NO_POSIX_BACKTRACKING (BGC_RE_UNMATCHED_RIGHT_PAREN_ORD << 1)
#define BGC_RE_NO_GNU_OPS (BGC_RE_NO_POSIX_BACKTRACKING << 1)
#define BGC_RE_DEBUG (BGC_RE_NO_GNU_OPS << 1)
/* un intervalo mal formado ("a{2", "a{3,2}") es texto, no un error */
#define BGC_RE_INVALID_INTERVAL_ORD (BGC_RE_DEBUG << 1)

/* This global variable defines the particular regexp syntax to use (for
   some interfaces).  When a regexp is compiled, the syntax used is
   stored in the pattern buffer, so changing this does not affect
   already-compiled regexps.  */
BGC_API extern bgc_reg_syntax_t bgc_re_syntax_options;

/* [bgdcore] Tope de pasos del matcher por llamada (por defecto 67108864). El motor original de BGD2 puede entrar en un
   bucle infinito con ciertos patrones; al superarse el tope, bgc_re_match_2/bgc_re_search devuelven -2 (error interno) en
   vez de colgarse. 0 desactiva el limite. */
BGC_API extern long bgc_re_max_steps;

/* Define combinations of the above bits for the standard possibilities.
   (The [[[ comments delimit what gets put into the Texinfo file, so
   don't delete them!)  */
/* [[[begin syntaxes]]] */
#define BGC_RE_SYNTAX_EMACS 0

#define BGC_RE_SYNTAX_AWK							\
  (BGC_RE_BACKSLASH_ESCAPE_IN_LISTS | BGC_RE_DOT_NOT_NULL			\
   | BGC_RE_NO_BK_PARENS            | BGC_RE_NO_BK_REFS				\
   | BGC_RE_NO_BK_VBAR               | BGC_RE_NO_EMPTY_RANGES			\
   | BGC_RE_UNMATCHED_RIGHT_PAREN_ORD)

#define BGC_RE_SYNTAX_POSIX_AWK 						\
  (BGC_RE_SYNTAX_POSIX_EXTENDED | BGC_RE_BACKSLASH_ESCAPE_IN_LISTS)

#define BGC_RE_SYNTAX_GREP							\
  (BGC_RE_BK_PLUS_QM              | BGC_RE_CHAR_CLASSES				\
   | BGC_RE_HAT_LISTS_NOT_NEWLINE | BGC_RE_INTERVALS				\
   | BGC_RE_NEWLINE_ALT)

#define BGC_RE_SYNTAX_EGREP							\
  (BGC_RE_CHAR_CLASSES        | BGC_RE_CONTEXT_INDEP_ANCHORS			\
   | BGC_RE_CONTEXT_INDEP_OPS | BGC_RE_HAT_LISTS_NOT_NEWLINE			\
   | BGC_RE_NEWLINE_ALT       | BGC_RE_NO_BK_PARENS				\
   | BGC_RE_NO_BK_VBAR)

#define BGC_RE_SYNTAX_POSIX_EGREP						\
  (BGC_RE_SYNTAX_EGREP | BGC_RE_INTERVALS | BGC_RE_NO_BK_BRACES)

/* P1003.2/D11.2, section 4.20.7.1, lines 5078ff.  */
#define BGC_RE_SYNTAX_ED BGC_RE_SYNTAX_POSIX_BASIC

#define BGC_RE_SYNTAX_SED BGC_RE_SYNTAX_POSIX_BASIC

/* Syntax bits common to both basic and extended POSIX regex syntax.  */
#define BGC__RE_SYNTAX_POSIX_COMMON						\
  (BGC_RE_CHAR_CLASSES | BGC_RE_DOT_NEWLINE      | BGC_RE_DOT_NOT_NULL		\
   | BGC_RE_INTERVALS  | BGC_RE_NO_EMPTY_RANGES)

#define BGC_RE_SYNTAX_POSIX_BASIC						\
  (BGC__RE_SYNTAX_POSIX_COMMON | BGC_RE_BK_PLUS_QM)

/* Differs from ..._POSIX_BASIC only in that BGC_RE_BK_PLUS_QM becomes
   BGC_RE_LIMITED_OPS, i.e., \? \+ \| are not recognized.  Actually, this
   isn't minimal, since other operators, such as \`, aren't disabled.  */
#define BGC_RE_SYNTAX_POSIX_MINIMAL_BASIC					\
  (BGC__RE_SYNTAX_POSIX_COMMON | BGC_RE_LIMITED_OPS)

#define BGC_RE_SYNTAX_POSIX_EXTENDED					\
  (BGC__RE_SYNTAX_POSIX_COMMON | BGC_RE_CONTEXT_INDEP_ANCHORS			\
   | BGC_RE_CONTEXT_INDEP_OPS  | BGC_RE_NO_BK_BRACES				\
   | BGC_RE_NO_BK_PARENS       | BGC_RE_NO_BK_VBAR				\
   | BGC_RE_UNMATCHED_RIGHT_PAREN_ORD)

/* Differs from ..._POSIX_EXTENDED in that BGC_RE_CONTEXT_INVALID_OPS
   replaces BGC_RE_CONTEXT_INDEP_OPS and BGC_RE_NO_BK_REFS is added.  */
#define BGC_RE_SYNTAX_POSIX_MINIMAL_EXTENDED				\
  (BGC__RE_SYNTAX_POSIX_COMMON  | BGC_RE_CONTEXT_INDEP_ANCHORS			\
   | BGC_RE_CONTEXT_INVALID_OPS | BGC_RE_NO_BK_BRACES				\
   | BGC_RE_NO_BK_PARENS        | BGC_RE_NO_BK_REFS				\
   | BGC_RE_NO_BK_VBAR	    | BGC_RE_UNMATCHED_RIGHT_PAREN_ORD)
/* [[[end syntaxes]]] */

/* Maximum number of duplicates an interval can allow.  Some systems
   (erroneously) define this in other header files, but we want our
   value, so remove any previous define.  */
#ifdef BGC_RE_DUP_MAX
#undef BGC_RE_DUP_MAX
#endif
#define BGC_RE_DUP_MAX ((1 << 15) - 1)


/* POSIX `cflags' bits (i.e., information for `bgc_regcomp').  */

/* If this bit is set, then use extended regular expression syntax.
   If not set, then use basic regular expression syntax.  */
#define BGC_REG_EXTENDED 1

/* If this bit is set, then ignore case when matching.
   If not set, then case is significant.  */
#define BGC_REG_ICASE (BGC_REG_EXTENDED << 1)

/* If this bit is set, then anchors do not match at newline
     characters in the string.
   If not set, then anchors do match at newlines.  */
#define BGC_REG_NEWLINE (BGC_REG_ICASE << 1)

/* If this bit is set, then report only success or fail in bgc_regexec.
   If not set, then returns differ between not matching and errors.  */
#define BGC_REG_NOSUB (BGC_REG_NEWLINE << 1)


/* POSIX `eflags' bits (i.e., information for bgc_regexec).  */

/* If this bit is set, then the beginning-of-line operator doesn't match
     the beginning of the string (presumably because it's not the
     beginning of a line).
   If not set, then the beginning-of-line operator does match the
     beginning of the string.  */
#define BGC_REG_NOTBOL 1

/* Like BGC_REG_NOTBOL, except for the end-of-line.  */
#define BGC_REG_NOTEOL (1 << 1)


/* If any error codes are removed, changed, or added, update the
   `re_error_msg' table in regex.c.  */
typedef enum
{
  BGC_REG_NOERROR = 0,	/* Success.  */
  BGC_REG_NOMATCH,		/* Didn't find a match (for bgc_regexec).  */

  /* POSIX bgc_regcomp return error codes.  (In the order listed in the
     standard.)  */
  BGC_REG_BADPAT,		/* Invalid pattern.  */
  BGC_REG_ECOLLATE,		/* Not implemented.  */
  BGC_REG_ECTYPE,		/* Invalid character class name.  */
  BGC_REG_EESCAPE,		/* Trailing backslash.  */
  BGC_REG_ESUBREG,		/* Invalid back reference.  */
  BGC_REG_EBRACK,		/* Unmatched left bracket.  */
  BGC_REG_EPAREN,		/* Parenthesis imbalance.  */
  BGC_REG_EBRACE,		/* Unmatched \{.  */
  BGC_REG_BADBR,		/* Invalid contents of \{\}.  */
  BGC_REG_ERANGE,		/* Invalid range end.  */
  BGC_REG_ESPACE,		/* Ran out of memory.  */
  BGC_REG_BADRPT,		/* No preceding re for repetition op.  */

  /* Error codes we've added.  */
  BGC_REG_EEND,		/* Premature end.  */
  BGC_REG_ESIZE,		/* Compiled pattern bigger than 2^16 bytes.  */
  BGC_REG_ERPAREN		/* Unmatched ) or \); not returned from bgc_regcomp.  */
} bgc_reg_errcode_t;

/* This data structure represents a compiled pattern.  Before calling
   the pattern compiler, the fields `buffer', `allocated', `fastmap',
   `translate', and `no_sub' can be set.  After the pattern has been
   compiled, the `re_nsub' field is available.  All other fields are
   private to the regex routines.  */

struct bgc_re_pattern_buffer
{
/* [[[begin pattern_buffer]]] */
	/* Space that holds the compiled pattern.  It is declared as
          `unsigned char *' because its elements are
           sometimes used as array indexes.  */
  unsigned char *buffer;

	/* Number of bytes to which `buffer' points.  */
  unsigned long allocated;

	/* Number of bytes actually used in `buffer'.  */
  unsigned long used;

        /* Syntax setting with which the pattern was compiled.  */
  bgc_reg_syntax_t syntax;

        /* Pointer to a fastmap, if any, otherwise zero.  bgc_re_search uses
           the fastmap, if there is one, to skip over impossible
           starting points for matches.  */
  char *fastmap;

        /* Either a translate table to apply to all characters before
           comparing them, or zero for no translation.  The translation
           is applied to a pattern when it is compiled and to a string
           when it is matched.  */
  char *translate;

	/* Number of subexpressions found by the compiler.  */
  size_t re_nsub;

        /* Zero if this pattern cannot match the empty string, one else.
           Well, in truth it's used only in `bgc_re_search_2', to see
           whether or not we should use the fastmap, so we don't set
           this absolutely perfectly; see `bgc_re_compile_fastmap' (the
           `duplicate' case).  */
  unsigned can_be_null : 1;

        /* If BGC_REGS_UNALLOCATED, allocate space in the `regs' structure
             for `max (BGC_RE_NREGS, re_nsub + 1)' groups.
           If BGC_REGS_REALLOCATE, reallocate space if necessary.
           If BGC_REGS_FIXED, use what's there.  */
#define BGC_REGS_UNALLOCATED 0
#define BGC_REGS_REALLOCATE 1
#define BGC_REGS_FIXED 2
  unsigned regs_allocated : 2;

        /* Set to zero when `regex_compile' compiles a pattern; set to one
           by `bgc_re_compile_fastmap' if it updates the fastmap.  */
  unsigned fastmap_accurate : 1;

        /* If set, `bgc_re_match_2' does not return information about
           subexpressions.  */
  unsigned no_sub : 1;

        /* If set, a beginning-of-line anchor doesn't match at the
           beginning of the string.  */
  unsigned not_bol : 1;

        /* Similarly for an end-of-line anchor.  */
  unsigned not_eol : 1;

        /* If true, an anchor at a newline matches.  */
  unsigned newline_anchor : 1;

/* [[[end pattern_buffer]]] */
};

typedef struct bgc_re_pattern_buffer bgc_regex_t;


/* search.c (search_buffer) in Emacs needs this one opcode value.  It is
   defined both in `regex.c' and here.  */
#define BGC_RE_EXACTN_VALUE 1

/* Type for byte offsets within the string.  POSIX mandates this.  */
typedef int bgc_regoff_t;


/* This is the structure we store register match data in.  See
   regex.texinfo for a full description of what registers match.  */
struct bgc_re_registers
{
  unsigned num_regs;
  bgc_regoff_t *start;
  bgc_regoff_t *end;
};


/* If `regs_allocated' is BGC_REGS_UNALLOCATED in the pattern buffer,
   `bgc_re_match_2' returns information about at least this many registers
   the first time a `regs' structure is passed.  */
#ifndef BGC_RE_NREGS
#define BGC_RE_NREGS 30
#endif


/* POSIX specification for registers.  Aside from the different names than
   `bgc_re_registers', POSIX uses an array of structures, instead of a
   structure of arrays.  */
typedef struct
{
  bgc_regoff_t rm_so;  /* Byte offset from string's start to substring's start.  */
  bgc_regoff_t rm_eo;  /* Byte offset from string's start to substring's end.  */
} bgc_regmatch_t;

/* Declarations for routines.  */

/* To avoid duplicating every routine declaration -- once with a
   prototype (if we are ANSI), and once without (if we aren't) -- we
   use the following macro to declare argument types.  This
   unfortunately clutters up the declarations a bit, but I think it's
   worth it.  */

#if __STDC__

#define BGC_RE_ARGS(args) args

#else /* not __STDC__ */

#define BGC_RE_ARGS(args) ()

#endif /* not __STDC__ */

/* Sets the current default syntax to SYNTAX, and return the old syntax.
   You can also simply assign to the `bgc_re_syntax_options' variable.  */
BGC_API bgc_reg_syntax_t bgc_re_set_syntax BGC_RE_ARGS ((bgc_reg_syntax_t syntax));

/* Compile the regular expression PATTERN, with length LENGTH
   and syntax given by the global `bgc_re_syntax_options', into the buffer
   BUFFER.  Return NULL if successful, and an error string if not.  */
BGC_API const char *bgc_re_compile_pattern
  BGC_RE_ARGS ((const char *pattern, int length,
             struct bgc_re_pattern_buffer *buffer));


/* Compile a fastmap for the compiled pattern in BUFFER; used to
   accelerate searches.  Return 0 if successful and -2 if was an
   internal error.  */
BGC_API int bgc_re_compile_fastmap BGC_RE_ARGS ((struct bgc_re_pattern_buffer *buffer));


/* Search in the string STRING (with length LENGTH) for the pattern
   compiled into BUFFER.  Start searching at position START, for RANGE
   characters.  Return the starting position of the match, -1 for no
   match, or -2 for an internal error.  Also return register
   information in REGS (if REGS and BUFFER->no_sub are nonzero).  */
BGC_API int bgc_re_search
  BGC_RE_ARGS ((struct bgc_re_pattern_buffer *buffer, const char *string,
            int length, int start, int range, struct bgc_re_registers *regs));


/* Like `bgc_re_search', but search in the concatenation of STRING1 and
   STRING2.  Also, stop searching at index START + STOP.  */
BGC_API int bgc_re_search_2
  BGC_RE_ARGS ((struct bgc_re_pattern_buffer *buffer, const char *string1,
             int length1, const char *string2, int length2,
             int start, int range, struct bgc_re_registers *regs, int stop));


/* Like `bgc_re_search', but return how many characters in STRING the regexp
   in BUFFER matched, starting at position START.  */
BGC_API int bgc_re_match
  BGC_RE_ARGS ((struct bgc_re_pattern_buffer *buffer, const char *string,
             int length, int start, struct bgc_re_registers *regs));


/* Relates to `bgc_re_match' as `bgc_re_search_2' relates to `bgc_re_search'.  */
BGC_API int bgc_re_match_2
  BGC_RE_ARGS ((struct bgc_re_pattern_buffer *buffer, const char *string1,
             int length1, const char *string2, int length2,
             int start, struct bgc_re_registers *regs, int stop));


/* Set REGS to hold NUM_REGS registers, storing them in STARTS and
   ENDS.  Subsequent matches using BUFFER and REGS will use this memory
   for recording register information.  STARTS and ENDS must be
   allocated with malloc, and must each be at least `NUM_REGS * sizeof
   (bgc_regoff_t)' bytes long.

   If NUM_REGS == 0, then subsequent matches should allocate their own
   register data.

   Unless this function is called, the first search or match using
   PATTERN_BUFFER will allocate its own register data, without
   freeing the old data.  */
BGC_API void bgc_re_set_registers
  BGC_RE_ARGS ((struct bgc_re_pattern_buffer *buffer, struct bgc_re_registers *regs,
             unsigned num_regs, bgc_regoff_t *starts, bgc_regoff_t *ends));

/* 4.2 bsd compatibility.  */
BGC_API char *bgc_re_comp BGC_RE_ARGS ((const char *));
BGC_API int bgc_re_exec BGC_RE_ARGS ((const char *));

/* POSIX compatibility.  */
/* [bgdcore] Si bgc_regcomp falla libera todo: no hay que llamar a bgc_regfree en ese caso. */
BGC_API int bgc_regcomp BGC_RE_ARGS ((bgc_regex_t *preg, const char *pattern, int cflags));
BGC_API int bgc_regexec
  BGC_RE_ARGS ((const bgc_regex_t *preg, const char *string, size_t nmatch,
             bgc_regmatch_t pmatch[], int eflags));
BGC_API size_t bgc_regerror
  BGC_RE_ARGS ((int errcode, const bgc_regex_t *preg, char *errbuf,
             size_t errbuf_size));
BGC_API void bgc_regfree BGC_RE_ARGS ((bgc_regex_t *preg));

BGC_END_DECLS

#endif /* not BGDCORE_REGEX_H */

/*
Local variables:
make-backup-files: t
version-control: t
trim-versions-without-asking: nil
End:
*/
