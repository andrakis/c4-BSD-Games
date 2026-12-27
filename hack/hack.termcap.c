/*	$NetBSD: hack.termcap.c,v 1.12 2003/04/02 18:36:40 jsm Exp $	*/
/* For Linux: still using old termcap interface from version 1.9.  */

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

#include <sys/cdefs.h>
#ifndef lint
__RCSID("$NetBSD: hack.termcap.c,v 1.12 2003/04/02 18:36:40 jsm Exp $");
#endif				/* not lint */

#include <string.h>
#include <termios.h>
#if !defined(C4BSD_GUEST) && !defined(C4BSD_H)	/* c4: upstream's, on a real libc */
#include <termcap.h>
#endif
#include <stdlib.h>
#include <unistd.h>
#include "hack.h"
#include "extern.h"
#include "def.flag.h"		/* for flags.nonull */

#if !defined(C4BSD_GUEST) && !defined(C4BSD_H)	/* c4: upstream's, on a real libc */
static char     tbuf[512];
#else	/* c4: the cross build */
/*
 * c4: there is no termcap here. Hack's terminal is curses (PDCurses), and these
 * move and clear with it: c4/hack/c4hack.c. The rest of hack writes to stdout,
 * which c4hack.c puts on the screen as a terminal would.
 */
static char     cap[] = "";
#endif
char           *HO, *CL, *CE, *UP, *CM, *ND, *XD, *BC, *SO, *SE, *TI, *TE;
#if !defined(C4BSD_GUEST) && !defined(C4BSD_H)	/* c4: upstream's, on a real libc */
static char    *VS, *VE;
static int      SG;
#endif
char            PC = '\0';
char           *CD;		/* tested in pri.c: docorner() */
int             CO, LI;		/* used in pri.c and whatis.c */

void
startup()
{
#if !defined(C4BSD_GUEST) && !defined(C4BSD_H)	/* c4: upstream's, on a real libc */
	char           *term;
	char           *tptr;
	char           *tbufptr, *pc;

	tptr = (char *) alloc(1024);

	tbufptr = tbuf;
	if (!(term = getenv("TERM")))
		error("Can't get TERM.");
	if (!strncmp(term, "5620", 4))
		flags.nonull = 1;	/* this should be a termcap flag */
	if (tgetent(tptr, term) < 1)
		error("Unknown terminal type: %s.", term);
	if ((pc = tgetstr("pc", &tbufptr)) != NULL)
		PC = *pc;
	if (!(BC = tgetstr("bc", &tbufptr))) {
		if (!tgetflag("bs"))
			error("Terminal must backspace.");
		BC = tbufptr;
		tbufptr += 2;
		*BC = '\b';
	}
	HO = tgetstr("ho", &tbufptr);
	CO = tgetnum("co");
	LI = tgetnum("li");
	if (CO < COLNO || LI < ROWNO + 2)
		setclipped();
	if (!(CL = tgetstr("cl", &tbufptr)))
		error("Hack needs CL.");
	ND = tgetstr("nd", &tbufptr);
	if (tgetflag("os"))
		error("Hack can't have OS.");
	CE = tgetstr("ce", &tbufptr);
	UP = tgetstr("up", &tbufptr);
	/*
	 * It seems that xd is no longer supported, and we should use a
	 * linefeed instead; unfortunately this requires resetting CRMOD, and
	 * many output routines will have to be modified slightly. Let's
	 * leave that till the next release.
	 */
	XD = tgetstr("xd", &tbufptr);
	/* not: 		XD = tgetstr("do", &tbufptr); */
	if (!(CM = tgetstr("cm", &tbufptr))) {
		if (!UP && !HO)
			error("Hack needs CM or UP or HO.");
		printf("Playing hack on terminals without cm is suspect...\n");
		getret();
	}
	SO = tgetstr("so", &tbufptr);
	SE = tgetstr("se", &tbufptr);
	SG = tgetnum("sg");	/* -1: not fnd; else # of spaces left by so */
	if (!SO || !SE || (SG > 0))
		SO = SE = 0;
	CD = tgetstr("cd", &tbufptr);
#else	/* c4: the cross build */
	hk_start();
	/* what it can do: everything, by curses */
	HO = CL = CE = UP = CM = ND = XD = BC = SO = SE = CD = cap;
	TI = TE = 0;
	CO = 80;
	LI = 24;
#endif
	set_whole_screen();	/* uses LI and CD */
#if !defined(C4BSD_GUEST) && !defined(C4BSD_H)	/* c4: upstream's, on a real libc */
	if (tbufptr - tbuf > (int)sizeof(tbuf))
		error("TERMCAP entry too big...\n");
	free(tptr);
#endif
}

void
start_screen()
{
#if !defined(C4BSD_GUEST) && !defined(C4BSD_H)	/* c4: upstream's, on a real libc */
	xputs(TI);
	xputs(VS);
#endif
}

void
end_screen()
{
#if !defined(C4BSD_GUEST) && !defined(C4BSD_H)	/* c4: upstream's, on a real libc */
	xputs(VE);
	xputs(TE);
#else	/* c4: the cross build */
	hk_end();
#endif
}

/* Cursor movements */
void
curs(x, y)
	int             x, y;	/* not xchar: perhaps xchar is unsigned and
				 * curx-x would be unsigned as well */
{
#if !defined(C4BSD_GUEST) && !defined(C4BSD_H)	/* c4: upstream's, on a real libc */

	if (y == cury && x == curx)
		return;
	if (!ND && (curx != x || x <= 3)) {	/* Extremely primitive */
		cmov(x, y);	/* bunker!wtm */
		return;
	}
	if (abs(cury - y) <= 3 && abs(curx - x) <= 3)
		nocmov(x, y);
	else if ((x <= 3 && abs(cury - y) <= 3) || (!CM && x < abs(curx - x))) {
		(void) putchar('\r');
		curx = 1;
		nocmov(x, y);
	} else if (!CM) {
		nocmov(x, y);
	} else
		cmov(x, y);
#else	/* c4: the cross build */
	cmov(x, y);
#endif
}

void
nocmov(x, y)
	int x, y;
{
#if !defined(C4BSD_GUEST) && !defined(C4BSD_H)	/* c4: upstream's, on a real libc */
	if (cury > y) {
		if (UP) {
			while (cury > y) {	/* Go up. */
				xputs(UP);
				cury--;
			}
		} else if (CM) {
			cmov(x, y);
		} else if (HO) {
			home();
			curs(x, y);
		}		/* else impossible("..."); */
	} else if (cury < y) {
		if (XD) {
			while (cury < y) {
				xputs(XD);
				cury++;
			}
		} else if (CM) {
			cmov(x, y);
		} else {
			while (cury < y) {
				xputc('\n');
				curx = 1;
				cury++;
			}
		}
	}
	if (curx < x) {		/* Go to the right. */
		if (!ND)
			cmov(x, y);
		else		/* bah */
			/* should instead print what is there already */
			while (curx < x) {
				xputs(ND);
				curx++;
			}
	} else if (curx > x) {
		while (curx > x) {	/* Go to the left. */
			xputs(BC);
			curx--;
		}
	}
#else	/* c4: the cross build */
	cmov(x, y);
#endif
}

void
cmov(x, y)
	int x, y;
{
#if !defined(C4BSD_GUEST) && !defined(C4BSD_H)	/* c4: upstream's, on a real libc */
	xputs(tgoto(CM, x - 1, y - 1));
#else	/* c4: the cross build */
	hk_move(x - 1, y - 1);
#endif
	cury = y;
	curx = x;
}

int
xputc(c)
	char            c;
{
#if !defined(C4BSD_GUEST) && !defined(C4BSD_H)	/* c4: upstream's, on a real libc */
	return (fputc(c, stdout));
#else	/* c4: the cross build */
	return (putchar(c));
#endif
}

void
xputs(s)
	char           *s;
{
#if !defined(C4BSD_GUEST) && !defined(C4BSD_H)	/* c4: upstream's, on a real libc */
	tputs(s, 1, xputc);
#else	/* c4: the cross build */
	fputs(s, stdout);
#endif
}

void
cl_end()
{
#if !defined(C4BSD_GUEST) && !defined(C4BSD_H)	/* c4: upstream's, on a real libc */
	if (CE)
		xputs(CE);
	else {			/* no-CE fix - free after Harold Rynes */
		/*
		 * this looks terrible, especially on a slow terminal but is
		 * better than nothing
		 */
		int cx = curx, cy = cury;

		while (curx < COLNO) {
			xputc(' ');
			curx++;
		}
		curs(cx, cy);
	}
#else	/* c4: the cross build */
	hk_clear(1);
#endif
}

void
clear_screen()
{
#if !defined(C4BSD_GUEST) && !defined(C4BSD_H)	/* c4: upstream's, on a real libc */
	xputs(CL);
#else	/* c4: the cross build */
	hk_clear(0);
	hk_move(0, 0);
#endif
	curx = cury = 1;
}

void
home()
{
#if !defined(C4BSD_GUEST) && !defined(C4BSD_H)	/* c4: upstream's, on a real libc */
	if (HO)
		xputs(HO);
	else if (CM)
		xputs(tgoto(CM, 0, 0));
	else
		curs(1, 1);	/* using UP ... */
#else	/* c4: the cross build */
	hk_move(0, 0);
#endif
	curx = cury = 1;
}

void
standoutbeg()
{
#if !defined(C4BSD_GUEST) && !defined(C4BSD_H)	/* c4: upstream's, on a real libc */
	if (SO)
		xputs(SO);
#else	/* c4: the cross build */
	hk_standout(1);
#endif
}

void
standoutend()
{
#if !defined(C4BSD_GUEST) && !defined(C4BSD_H)	/* c4: upstream's, on a real libc */
	if (SE)
		xputs(SE);
#else	/* c4: the cross build */
	hk_standout(0);
#endif
}

void
backsp()
{
#if !defined(C4BSD_GUEST) && !defined(C4BSD_H)	/* c4: upstream's, on a real libc */
	xputs(BC);
#else	/* c4: the cross build */
	putchar('\b');
#endif
	curx--;
}

void
bell()
{
#if !defined(C4BSD_GUEST) && !defined(C4BSD_H)	/* c4: upstream's, on a real libc */
	(void) putchar('\007');	/* curx does not change */
	(void) fflush(stdout);
#else	/* c4: the cross build */
	hk_bell();	/* curx does not change */
#endif
}

void
delay_output()
{
#if !defined(C4BSD_GUEST) && !defined(C4BSD_H)	/* c4: upstream's, on a real libc */

	/* delay 50 ms - could also use a 'nap'-system call */
	  /* or the usleep call like this :-) */
#else	/* c4: the cross build */
	/* delay 50 ms, with what has been drawn on the screen */
	(void) fflush(stdout);
#endif
	usleep(50000);
}

void
cl_eos()
{				/* free after Robert Viduya *//* must only be
				 * called with curx = 1 */
#if !defined(C4BSD_GUEST) && !defined(C4BSD_H)	/* c4: upstream's, on a real libc */

	if (CD)
		xputs(CD);
	else {
		int             cx = curx, cy = cury;
		while (cury <= LI - 2) {
			cl_end();
			xputc('\n');
			curx = 1;
			cury++;
		}
		cl_end();
		curs(cx, cy);
	}
#else	/* c4: the cross build */
	hk_clear(2);
#endif
}
