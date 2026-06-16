/*
 * lemrc.c - get default fonts from local file.
 *
 * copyright (c) by Alan W. Paeth, 1987. All rights reserved.
 */

#include	"lem.h"
#include	"lemfont.h"

#define		FONTPATH	"/usr/local/lib/lemming/fonts/"
#define		FONTEXTN	".bf"

leminit()
{
	char	rcname[100];
	char	rcline[RCLINE];
	FILE	*f;
	int	i;
	int	items;
	char	*getenv();

	/*
	 * Generate local and global names.
	 */
	(void)sprintf(rcname, "./%s", RCNAME);
	f = fopen(rcname, "r");
	if (!f) {
		(void)sprintf(rcname, "%s/%s", getenv("HOME"), RCNAME);
		f = fopen(rcname, "r");
	}
	if (!f) {
		lemfont[1].psize = DEFPSIZEFT;
		lemfont[1].thick = DEFDENSEFT;
		lemfont[1].dsp = DEFIKRFT;
		lemfont[1].tyr = DEFTYRFT;
		lemfont[1].tyb = DEFTYBFT;
		lemfont[1].tyi = DEFTYIFT;
		lemfont[1].psr = DEFPSRFT;
		lemfont[1].psb = DEFPSBFT;
		lemfont[1].psi = DEFPSIFT;
		rclen = 1;
	}
	else {
		for ( ; ; ) {
			char	dsp[20];
			char	tyr[20];
			char	tyb[20];
			char	tyi[20];
			char	psr[20];
			char	psb[20];
			char	psi[20];

			(void)fgets(rcline, RCLINE, f);
			if (feof(f)) {
				break;
			}
			if ((rcline[0] >= '0') && (rcline[0] <= '9')) {
				rclen++;
				if (rclen >= RCLEN) {
					err(".rc file too long", (char *)NULL);
				}
				items = sscanf(rcline, "%d %d %s %s %s %s %s %s %s",
					       &lemfont[rclen].psize, &lemfont[rclen].thick,
					       dsp, tyr, tyb, tyi, psr, psb, psi);
				if (items != RCWIDTH) {
					err("wrong line length in .rc file", (char *)NULL);
				}
				lemfont[rclen].dsp = salloc(dsp);
				lemfont[rclen].tyr = salloc(tyr);
				lemfont[rclen].tyb = salloc(tyb);
				lemfont[rclen].tyi = salloc(tyi);
				lemfont[rclen].psr = salloc(psr);
				lemfont[rclen].psb = salloc(psb);
				lemfont[rclen].psi = salloc(psi);
			}
		}
		if (rclen == 0) {
			err(".lemrc file was empty", (char *)NULL);
		}
	}
	rclen++;
	if (f) {
		(void)fclose(f);
	}

	/*
	 * Now set up default display fonts.
	 */
	for (i = 1 ; i < rclen ; i++) {
		char	fontname[100];

		(void)sprintf(fontname, "%s%s%d%s", FONTPATH, lemfont[i].dsp, lemfont[i].psize, FONTEXTN);
		bfont[i] = fontload(fontname);
		if (!bfont[i]) {
			err("can't load font \"%s\"", &fontname[0]);
		}
	}
	return;
}
