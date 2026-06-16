/*
 * lemop.c - operate on objects (and update the display)
 *
 * copyright (c) by Alan W. Paeth, 1987. All rights reserved.
 */

#include	"lem.h"

objectop(i, instatus, outstatus)
int	i;
int	instatus;
int	outstatus;
{
	int		col;
	register pel	objp;

	objp = objs[i];
	if (i && (POstat == instatus)) {
		if ( instatus == SEL) {
			anysel--;
		}
		if (outstatus == SEL) {
			anysel++;
		}
		POstat = outstatus;
		switch(POstat) {
		case DEL:
			col = ERASECOL;
			break;
		case UNDEL:
			col = DRAWCOL;
			break;
		case SEL:
			col = SELECTCOL;
			break;
		}
		objdraw(i, col);
		if (POdel && (i == markobj)) {
			markobj = 0;
		}
		changes |= ((instatus == DEL) || (outstatus == DEL));
	}
	return;
}

any(i, opcode)
int	i;
int	opcode;
{
	register pel	objp;

	objp = objs[i];
	if (POgroup) {
		all(opcode, POgroup);
	}
	else {
		switch(opcode) {
		case SELECT:
			objectop(i, UNDEL, SEL);
			break;
		case DESELECT:
			objectop(i, SEL, UNDEL);
			break;
		case DELETE:
			objectop(i, SEL, DEL);
			break;
		case UNDELETE:
			objectop(i, DEL, SEL);
			break;
		}
	}
	return;
}

all(opcode, group)
int	opcode;
int	group;
{
	int		i;
	int		saveg;
	register pel	objp;

	for (i = 1 ; i < lastobj ; i++) {
		objp = objs[i];
		if (!group || POgroup == group) {
			saveg = POgroup;
			POgroup = 0;
			any(i, opcode);
			POgroup = saveg;
		}
	}
	return;
}
