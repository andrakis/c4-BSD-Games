/*	$NetBSD: def.flag.h,v 1.5 2003/04/02 18:36:34 jsm Exp $	*/

/*
 * Copyright (c) 1985, Stichting Centrum voor Wiskunde en Informatica,
 * Amsterdam
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are
 * met:
 *
 * - Redistributions of source code must retain the above copyright notice,
 * this list of conditions and the following disclaimer.
 *
 * - Redistributions in binary form must reproduce the above copyright
 * notice, this list of conditions and the following disclaimer in the
 * documentation and/or other materials provided with the distribution.
 *
 * - Neither the name of the Stichting Centrum voor Wiskunde en
 * Informatica, nor the names of its contributors may be used to endorse or
 * promote products derived from this software without specific prior
 * written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS
 * IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED
 * TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A
 * PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER
 * OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
 * PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
 * LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
 * NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/*
 * Copyright (c) 1982 Jay Fenlason <hack@gnu.org>
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. The name of the author may not be used to endorse or promote products
 *    derived from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED ``AS IS'' AND ANY EXPRESS OR IMPLIED WARRANTIES,
 * INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY
 * AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.  IN NO EVENT SHALL
 * THE AUTHOR BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF
 * ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#ifndef _DEF_FLAG_H_
#define _DEF_FLAG_H_
struct flag {
	unsigned ident;		/* social security number for each monster */
#if !defined(C4BSD_GUEST) && !defined(C4BSD_H)	/* c4: upstream's, on a real libc */
	unsigned debug:1;	/* in debugging mode */
#else	/* c4: the cross build */
	uchar debug;	/* in debugging mode */
#endif
#define	wizard	flags.debug
#if !defined(C4BSD_GUEST) && !defined(C4BSD_H)	/* c4: upstream's, on a real libc */
	unsigned toplin:2;	/* a top line (message) has been printed */
#else	/* c4: the cross build */
	uchar toplin;	/* a top line (message) has been printed */
#endif
				/* 0: top line empty; 2: no --More-- reqd. */
#if !defined(C4BSD_GUEST) && !defined(C4BSD_H)	/* c4: upstream's, on a real libc */
	unsigned cbreak:1;	/* in cbreak mode, rogue format */
	unsigned standout:1;	/* use standout for --More-- */
	unsigned nonull:1;	/* avoid sending nulls to the terminal */
	unsigned time:1;	/* display elapsed 'time' */
	unsigned nonews:1;	/* suppress news printing */
	unsigned notombstone:1;
#else	/* c4: the cross build */
	uchar cbreak;	/* in cbreak mode, rogue format */
	uchar standout;	/* use standout for --More-- */
	uchar nonull;	/* avoid sending nulls to the terminal */
	uchar time;	/* display elapsed 'time' */
	uchar nonews;	/* suppress news printing */
	uchar notombstone;
#endif
	unsigned end_top, end_around;	/* describe desired score list */
#if !defined(C4BSD_GUEST) && !defined(C4BSD_H)	/* c4: upstream's, on a real libc */
	unsigned end_own:1;		/* idem (list all own scores) */
	unsigned no_rest_on_space:1;	/* spaces are ignored */
	unsigned beginner:1;
	unsigned female:1;
	unsigned invlet_constant:1;	/* let objects keep their
					   inventory symbol */
#else	/* c4: the cross build */
	uchar end_own;		/* idem (list all own scores) */
	uchar no_rest_on_space;	/* spaces are ignored */
	uchar beginner;
	uchar female;
	uchar invlet_constant;	/* let objects keep their
					   inventory symbol */
#endif
#if !defined(C4BSD_GUEST) && !defined(C4BSD_H)	/* c4: upstream's, on a real libc */
	unsigned move:1;
	unsigned mv:1;
	unsigned run:3;		/* 0: h (etc), 1: H (etc), 2: fh (etc) */
#else	/* c4: the cross build */
	uchar move;
	uchar mv;
	uchar run;		/* 0: h (etc), 1: H (etc), 2: fh (etc) */
#endif
				/* 3: FH, 4: ff+, 5: ff-, 6: FF+, 7: FF- */
#if !defined(C4BSD_GUEST) && !defined(C4BSD_H)	/* c4: upstream's, on a real libc */
	unsigned nopick:1;	/* do not pickup objects */
	unsigned echo:1;	/* 1 to echo characters */
	unsigned botl:1;	/* partially redo status line */
	unsigned botlx:1;	/* print an entirely new bottom line */
	unsigned nscrinh:1;	/* inhibit nscr() in pline(); */
	unsigned made_amulet:1;
	unsigned no_of_wizards:2;/* 0, 1 or 2 (wizard and his shadow) */
#else	/* c4: the cross build */
	uchar nopick;	/* do not pickup objects */
	uchar echo;	/* 1 to echo characters */
	uchar botl;	/* partially redo status line */
	uchar botlx;	/* print an entirely new bottom line */
	uchar nscrinh;	/* inhibit nscr() in pline(); */
	uchar made_amulet;
	uchar no_of_wizards;/* 0, 1 or 2 (wizard and his shadow) */
#endif
				/* reset from 2 to 1, but never to 0 */
#if !defined(C4BSD_GUEST) && !defined(C4BSD_H)	/* c4: upstream's, on a real libc */
	unsigned moonphase:3;
#else	/* c4: the cross build */
	uchar moonphase;
#endif
#define	NEW_MOON	0
#define	FULL_MOON	4

};

extern struct flag flags;

#endif /* _DEF_FLAG_H_ */
